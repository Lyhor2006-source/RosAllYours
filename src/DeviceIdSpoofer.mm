// Objective-C++, ROS Hariki iOS v151, iOS arm64.
// Targets verified v151 device-tracking paths:
//  - HK.framework/HK (0x14afc, 0x233f0): Keychain service "pro.hariki.ros.device" / account "hwid"
//    and UIDevice.identifierForVendor fallback, sent via HTTP header "X-ROS-HWID".
//  - client (0x1001aa578 NtSdkBase::getUdid, 0x10072209c DeviceInfo::getiOSUUID,
//    0x100210884 NtKeyChainHelper): Keychain/UserDefaults "UDID", "DEVICE_ID", "GB_DEVICE_ID"
//    and UIDevice.identifierForVendor fallback.
#import "DeviceIdSpoofer.h"
#import <Foundation/Foundation.h>
#import <Security/Security.h>
#import <UIKit/UIKit.h>
#import <objc/runtime.h>
#ifndef POSEIDON_DEBUG_LOGS
#define NSLog(...) ((void)0)
#endif
#include <pthread.h>
#include <string>

namespace DeviceIdSpoofer {
namespace {

NSString* const kEnabledKey = @"_ryomenx_spoofer_enabled";
NSString* const kSpoofedIdfvKey = @"_ryomenx_spoofed_idfv";
NSString* const kSyncedClientUdidKey = @"_ryomenx_client_udid_synced";

// Verified in HK.framework/HK at 0x0008bf9a and 0x0008bfb0 (used in 0x14afc and 0x233f0)
NSString* const kHarikiKeychainService = @"pro.hariki.ros.device";
NSString* const kHarikiKeychainAccount = @"hwid";

pthread_mutex_t g_mutex = PTHREAD_MUTEX_INITIALIZER;

struct ScopedLock {
    explicit ScopedLock(pthread_mutex_t& m) : m_(m) { pthread_mutex_lock(&m_); }
    ~ScopedLock() { pthread_mutex_unlock(&m_); }
    ScopedLock(const ScopedLock&) = delete;
    ScopedLock& operator=(const ScopedLock&) = delete;
    pthread_mutex_t& m_;
};
NSUUID* (*original_idfv)(id, SEL) = nullptr;
NSString* (*original_device_name)(id, SEL) = nullptr;
NSUUID* spoofed_idfv = nil;
bool installed = false;
std::string detected_id;
std::string active_uuid_buf;
std::string keychain_hwid_buf;
const char* status = "Inactive";

NSDictionary* HarikiHwidBaseQuery() {
    return @{
        (__bridge id)kSecClass: (__bridge id)kSecClassGenericPassword,
        (__bridge id)kSecAttrService: kHarikiKeychainService,
        (__bridge id)kSecAttrAccount: kHarikiKeychainAccount,
    };
}

NSString* ReadHarikiKeychainHwid() {
    NSMutableDictionary* query = [HarikiHwidBaseQuery() mutableCopy];
    query[(__bridge id)kSecReturnData] = @YES;
    query[(__bridge id)kSecMatchLimit] = (__bridge id)kSecMatchLimitOne;

    CFTypeRef result = nullptr;
    OSStatus err = SecItemCopyMatching((__bridge CFDictionaryRef)query, &result);
    id obj = CFBridgingRelease(result);
    if (err != errSecSuccess || ![obj isKindOfClass:[NSData class]]) {
        return nil;
    }
    NSString* str = [[NSString alloc] initWithData:(NSData*)obj encoding:NSUTF8StringEncoding];
    return (str.length > 0) ? str : nil;
}

bool WriteHarikiKeychainHwid(NSString* uuidString) {
    if (uuidString.length == 0) return false;
    NSDictionary* baseQuery = HarikiHwidBaseQuery();
    SecItemDelete((__bridge CFDictionaryRef)baseQuery);

    NSData* data = [uuidString dataUsingEncoding:NSUTF8StringEncoding];
    if (!data) return false;

    NSMutableDictionary* addQuery = [baseQuery mutableCopy];
    addQuery[(__bridge id)kSecValueData] = data;
    addQuery[(__bridge id)kSecAttrAccessible] = (__bridge id)kSecAttrAccessibleAfterFirstUnlockThisDeviceOnly;

    OSStatus err = SecItemAdd((__bridge CFDictionaryRef)addQuery, nullptr);
    if (err == errSecSuccess) {
        const char* chars = [uuidString UTF8String];
        keychain_hwid_buf = chars ? chars : "";
        return true;
    }
    return false;
}

void ClearNetEaseClientDeviceIds() {
    // Verified in client: NtSdkBase::getUdid (0x1001aa578) and NtKeyChainHelper (0x100210884)
    NSArray<NSString*>* keys = @[@"UDID", @"DEVICE_ID", @"GB_DEVICE_ID"];
    NSUserDefaults* defaults = [NSUserDefaults standardUserDefaults];
    for (NSString* key in keys) {
        NSDictionary* query = @{
            (__bridge id)kSecClass: (__bridge id)kSecClassGenericPassword,
            (__bridge id)kSecAttrService: key,
            (__bridge id)kSecAttrAccount: key,
        };
        SecItemDelete((__bridge CFDictionaryRef)query);
        [defaults removeObjectForKey:key];
    }
    [defaults synchronize];
}

void EnsureSpoofedUuidLocked() {
    NSUserDefaults* defaults = [NSUserDefaults standardUserDefaults];
    if (!spoofed_idfv) {
        NSString* saved = [defaults stringForKey:kSpoofedIdfvKey];
        if (saved.length > 0) {
            spoofed_idfv = [[NSUUID alloc] initWithUUIDString:saved];
        }
        if (!spoofed_idfv) {
            spoofed_idfv = [NSUUID UUID];
            [defaults setObject:spoofed_idfv.UUIDString forKey:kSpoofedIdfvKey];
            [defaults synchronize];
        }
    }
    if (spoofed_idfv) {
        const char* chars = [spoofed_idfv.UUIDString UTF8String];
        active_uuid_buf = chars ? chars : "";
    }
}

NSUUID* hooked_idfv(id device, SEL selector) {
    NSUUID* current = nil;
    {
        ScopedLock lock(g_mutex);
        current = spoofed_idfv;
    }
    if (current) {
        return current;
    }
    return original_idfv ? original_idfv(device, selector) : nil;
}

NSString* hooked_device_name(id device, SEL selector) {
    if (installed) {
        return @"iPhone";
    }
    return original_device_name ? original_device_name(device, selector) : @"iPhone";
}

void RemoveFileIfExists(NSFileManager* fm, NSString* path) {
    if (path.length > 0 && [fm fileExistsAtPath:path]) {
        [fm removeItemAtPath:path error:nil];
    }
}

} // namespace

bool install() {
    NSString* executable = [[NSBundle mainBundle] objectForInfoDictionaryKey:@"CFBundleExecutable"];
    if (![executable isEqualToString:@"client"]) {
        status = "Wrong app executable";
        return false;
    }

    NSUserDefaults* defaults = [NSUserDefaults standardUserDefaults];
    if (!enabled_for_next_launch()) {
        status = "Inactive (click Spoof New Device ID to enable)";
        return false;
    }

    static dispatch_once_t once;
    dispatch_once(&once, ^{
        // Capture real hardware IDFV before swizzling UIDevice.identifierForVendor.
        detected_idfv();

        NSUUID* targetObj = nil;
        NSString* targetUuid = nil;
        {
            ScopedLock lock(g_mutex);
            EnsureSpoofedUuidLocked();
            targetObj = spoofed_idfv;
            targetUuid = [spoofed_idfv.UUIDString copy];
        }

        // Sync Hariki Keychain HWID before HK.framework reads pro.hariki.ros.device / hwid.
        bool keychainOk = false;
        {
            ScopedLock lock(g_mutex);
            keychainOk = WriteHarikiKeychainHwid(targetUuid);
        }

        // Reset NetEase client Keychain/UserDefaults UDID once per spoofed UUID so NtSdkBase
        // regenerates it through our hooked identifierForVendor.
        NSString* synced = [defaults stringForKey:kSyncedClientUdidKey];
        if (![synced isEqualToString:targetUuid]) {
            ClearNetEaseClientDeviceIds();
            [defaults setObject:targetUuid forKey:kSyncedClientUdidKey];
            [defaults synchronize];
        }

        Method method = class_getInstanceMethod([UIDevice class], @selector(identifierForVendor));
        if (!method) {
            status = keychainOk ? "Keychain HWID synced (IDFV missing)" : "IDFV method unavailable";
            installed = keychainOk;
            return;
        }

        IMP currentImp = method_getImplementation(method);
        if (currentImp != reinterpret_cast<IMP>(hooked_idfv)) {
            original_idfv = reinterpret_cast<NSUUID* (*)(id, SEL)>(
                method_setImplementation(method, reinterpret_cast<IMP>(hooked_idfv)));
        }

        Method nameMethod = class_getInstanceMethod([UIDevice class], @selector(name));
        if (nameMethod && method_getImplementation(nameMethod) != reinterpret_cast<IMP>(hooked_device_name)) {
            original_device_name = reinterpret_cast<NSString* (*)(id, SEL)>(
                method_setImplementation(nameMethod, reinterpret_cast<IMP>(hooked_device_name)));
        }

        NSUUID* observed = [[UIDevice currentDevice] identifierForVendor];
        bool idfvOk = (observed != nil && [observed isEqual:targetObj]);
        installed = idfvOk || keychainOk;
        if (idfvOk && keychainOk) {
            status = "Active (Keychain + IDFV + X-ROS-HWID)";
        } else if (idfvOk) {
            status = "Active (IDFV + X-ROS-HWID; Keychain write failed)";
        } else if (keychainOk) {
            status = "Partial (Keychain synced; IDFV hook failed)";
        } else {
            status = "Hook installation failed";
        }
    });
    return installed;
}

bool enabled_for_next_launch() {
    return [[NSUserDefaults standardUserDefaults] boolForKey:kEnabledKey];
}

void set_enabled_for_next_launch(bool enabled) {
    NSUserDefaults* defaults = [NSUserDefaults standardUserDefaults];
    [defaults setBool:enabled forKey:kEnabledKey];
    [defaults synchronize];
}

bool active() {
    ScopedLock lock(g_mutex);
    return installed && spoofed_idfv != nil;
}

void rotate_for_next_launch() {
    NSUUID* nextUuid = [NSUUID UUID];
    NSString* nextStr = nextUuid.UUIDString;

    {
        ScopedLock lock(g_mutex);
        spoofed_idfv = nextUuid;
        const char* chars = [nextStr UTF8String];
        active_uuid_buf = chars ? chars : "";
        WriteHarikiKeychainHwid(nextStr);
    }

    NSUserDefaults* defaults = [NSUserDefaults standardUserDefaults];
    [defaults setBool:YES forKey:kEnabledKey];
    [defaults setObject:nextStr forKey:kSpoofedIdfvKey];
    [defaults setObject:nextStr forKey:kSyncedClientUdidKey];
    [defaults synchronize];

    ClearNetEaseClientDeviceIds();
    NSLog(@"[DeviceIdSpoofer] Rotated HWID/UDID to: %@", nextStr);
}

void clear_hariki_session() {
    NSFileManager* fm = [NSFileManager defaultManager];

    // Verified in rosauthhook.dylib (_rosapi_clear_session at 0x5a78)
    NSString* cachesDir = [NSSearchPathForDirectoriesInDomains(NSCachesDirectory, NSUserDomainMask, YES) firstObject];
    if (cachesDir.length > 0) {
        RemoveFileIfExists(fm, [cachesDir stringByAppendingPathComponent:@"ros_session"]);
        RemoveFileIfExists(fm, [cachesDir stringByAppendingPathComponent:@"ros_session_user"]);
        RemoveFileIfExists(fm, [cachesDir stringByAppendingPathComponent:@"seclogin_state.json"]);
    }

    NSString* docsDir = [NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES) firstObject];
    if (docsDir.length > 0) {
        RemoveFileIfExists(fm, [docsDir stringByAppendingPathComponent:@"ros_auth.txt"]);
        RemoveFileIfExists(fm, [docsDir stringByAppendingPathComponent:@"ros_token.txt"]);
        RemoveFileIfExists(fm, [docsDir stringByAppendingPathComponent:@"seclogin_state.json"]);
    }

    NSString* appSupDir = [NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES) firstObject];
    if (appSupDir.length > 0) {
        RemoveFileIfExists(fm, [appSupDir stringByAppendingPathComponent:@"seclogin_state.json"]);
        RemoveFileIfExists(fm, [appSupDir stringByAppendingPathComponent:@"ros_hariki/seclogin_state.json"]);
    }

    NSLog(@"[DeviceIdSpoofer] Cleared Hariki session files");
}

const char* detected_idfv() {
    ScopedLock lock(g_mutex);
    if (detected_id.empty()) {
        UIDevice* device = [UIDevice currentDevice];
        NSUUID* value = original_idfv
            ? original_idfv(device, @selector(identifierForVendor))
            : [device identifierForVendor];
        NSString* uuid_string = [value UUIDString];
        const char* chars = [uuid_string UTF8String];
        detected_id = chars ? chars : "unavailable";
    }
    return detected_id.c_str();
}

const char* active_uuid_cstr() {
    ScopedLock lock(g_mutex);
    if (active_uuid_buf.empty()) {
        EnsureSpoofedUuidLocked();
    }
    return active_uuid_buf.empty() ? "none" : active_uuid_buf.c_str();
}

const char* keychain_hwid_cstr() {
    ScopedLock lock(g_mutex);
    if (keychain_hwid_buf.empty()) {
        NSString* hwid = ReadHarikiKeychainHwid();
        const char* chars = hwid ? [hwid UTF8String] : nullptr;
        keychain_hwid_buf = chars ? chars : "empty";
    }
    return keychain_hwid_buf.c_str();
}

bool activate_now() {
    rotate_for_next_launch();
    return install();
}

const char* status_message() {
    return status;
}

NSString* ActiveUuidNSString() {
    ScopedLock lock(g_mutex);
    return spoofed_idfv ? spoofed_idfv.UUIDString : nil;
}

} // namespace DeviceIdSpoofer
