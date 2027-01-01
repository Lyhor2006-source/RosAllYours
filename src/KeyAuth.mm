// Objective-C++, ROS Hariki v146 client, iOS arm64, native key authorization.
#import "KeyAuth.h"
#import "DeviceIdSpoofer.h"
#import "LegacyBypass.h"
#include "ObfStr.h"
#import <CFNetwork/CFNetwork.h>
#import <CommonCrypto/CommonHMAC.h>
#import <Foundation/Foundation.h>
#import <Security/Security.h>
#import <UIKit/UIKit.h>

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dlfcn.h>
#include <mach-o/dyld.h>
#include <mutex>
#include <string>
#include <sys/sysctl.h>
#include <thread>
#include <unistd.h>
#include <vector>

@interface PoseidonPinningDelegate : NSObject <NSURLSessionDelegate>
@end

@implementation PoseidonPinningDelegate
- (void)URLSession:(NSURLSession*)session
    didReceiveChallenge:(NSURLAuthenticationChallenge*)challenge
      completionHandler:(void (^)(NSURLSessionAuthChallengeDisposition, NSURLCredential*))completionHandler {
    (void)session;
    if (![challenge.protectionSpace.authenticationMethod isEqualToString:NSURLAuthenticationMethodServerTrust]) {
        completionHandler(NSURLSessionAuthChallengePerformDefaultHandling, nil);
        return;
    }
    SecTrustRef trust = challenge.protectionSpace.serverTrust;
    if (!trust) {
        completionHandler(NSURLSessionAuthChallengeCancelAuthenticationChallenge, nil);
        return;
    }
    CFErrorRef err = nullptr;
    if (!SecTrustEvaluateWithError(trust, &err)) {
        if (err) CFRelease(err);
        completionHandler(NSURLSessionAuthChallengeCancelAuthenticationChallenge, nil);
        return;
    }
    CFArrayRef chain = SecTrustCopyCertificateChain(trust);
    if (!chain || CFArrayGetCount(chain) == 0) {
        if (chain) CFRelease(chain);
        completionHandler(NSURLSessionAuthChallengeCancelAuthenticationChallenge, nil);
        return;
    }
    BOOL trustedPublicRoot = NO;
    BOOL blockedMitm = NO;
    CFIndex count = CFArrayGetCount(chain);
    for (CFIndex i = 0; i < count; ++i) {
        SecCertificateRef cert = (SecCertificateRef)CFArrayGetValueAtIndex(chain, i);
        NSString* summary = CFBridgingRelease(SecCertificateCopySubjectSummary(cert));
        if (!summary) continue;
        NSString* lower = [summary lowercaseString];
        if ([lower containsString:@"charles"] || [lower containsString:@"proxyman"] ||
            [lower containsString:@"portswigger"] || [lower containsString:@"burp"] ||
            [lower containsString:@"mitmproxy"] || [lower containsString:@"fiddler"] ||
            [lower containsString:@"httpcanary"] || [lower containsString:@"reqable"]) {
            blockedMitm = YES;
            break;
        }
        if (i == count - 1) {
            if ([lower containsString:@"isrg root"] || [lower containsString:@"let's encrypt"] ||
                [lower containsString:@"digicert"] || [lower containsString:@"cloudflare"] ||
                [lower containsString:@"google trust"] || [lower containsString:@"globalsign"] ||
                [lower containsString:@"sectigo"] || [lower containsString:@"usertrust"] ||
                [lower containsString:@"baltimore"]) {
                trustedPublicRoot = YES;
            }
        }
    }
    CFRelease(chain);
    if (blockedMitm || !trustedPublicRoot) {
        completionHandler(NSURLSessionAuthChallengeCancelAuthenticationChallenge, nil);
        return;
    }
    completionHandler(NSURLSessionAuthChallengeUseCredential, [NSURLCredential credentialForTrust:trust]);
}
@end

namespace KeyAuth {

namespace {

std::atomic<bool> gAuthorized{false};
std::atomic<bool> gBusy{false};
std::atomic<bool> gTampered{false};
std::atomic<int> gTamperReason{0}; // 0=none, 1=debugger, 2=reversing-dylib
std::atomic<double> gExpiryEpoch{0.0};
std::atomic<long long> gLastTamperCheckMs{0};
std::mutex gMutex;
std::string gStatus = "Enter your 0xposeidon license key";
std::string gDeviceId;
std::string gActiveKey;
std::array<std::uint8_t, 32> gPayloadKey{};
std::vector<std::uint8_t> gPayloadBlob;
bool gHasPayloadKey = false;
std::atomic<bool> gHeartbeatStarted{false};

void SecureZero(void* ptr, std::size_t len) {
    volatile std::uint8_t* p = static_cast<volatile std::uint8_t*>(ptr);
    while (len--) {
        *p++ = 0;
    }
}

void ClearPayloadKeyLocked() {
    SecureZero(gPayloadKey.data(), gPayloadKey.size());
    if (!gPayloadBlob.empty()) {
        SecureZero(gPayloadBlob.data(), gPayloadBlob.size());
        gPayloadBlob.clear();
    }
    gHasPayloadKey = false;
}

bool ParseHexKey(NSString* hexStr, std::array<std::uint8_t, 32>& outKey) {
    if (![hexStr isKindOfClass:[NSString class]] || hexStr.length != 64) {
        return false;
    }
    const char* s = [hexStr UTF8String];
    if (!s) return false;
    auto hexVal = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
        if (c >= 'A' && c <= 'F') return 10 + (c - 'A');
        return -1;
    };
    for (std::size_t i = 0; i < 32; ++i) {
        int hi = hexVal(s[i * 2]);
        int lo = hexVal(s[i * 2 + 1]);
        if (hi < 0 || lo < 0) return false;
        outKey[i] = static_cast<std::uint8_t>((hi << 4) | lo);
    }
    return true;
}

static NSString* const kSavedKeyDefaults = @"0xposeidon_license_key_v1";

std::string LoadOrCreatePersistentDeviceId() {
    static NSString* const kService = @"com.0xposeidon.hwid";
    static NSString* const kAccount = @"device_id_v1";

    NSDictionary* query = @{
        (__bridge id)kSecClass: (__bridge id)kSecClassGenericPassword,
        (__bridge id)kSecAttrService: kService,
        (__bridge id)kSecAttrAccount: kAccount,
        (__bridge id)kSecReturnData: @YES,
        (__bridge id)kSecMatchLimit: (__bridge id)kSecMatchLimitOne
    };
    CFTypeRef result = nullptr;
    if (SecItemCopyMatching((__bridge CFDictionaryRef)query, &result) == errSecSuccess && result) {
        NSData* data = CFBridgingRelease(result);
        if (data.length > 0 && data.length < 128) {
            NSString* stored = [[NSString alloc] initWithData:data encoding:NSUTF8StringEncoding];
            if (stored && stored.length > 0) {
                return [stored UTF8String];
            }
        }
    }

    // Always use the real unhooked hardware IDFV (never the Hariki spoofed UUID).
    const char* realIdfv = DeviceIdSpoofer::detected_idfv();
    NSString* idfv = (realIdfv && *realIdfv && std::strcmp(realIdfv, "unavailable") != 0)
                         ? [NSString stringWithUTF8String:realIdfv]
                         : [[[UIDevice currentDevice] identifierForVendor] UUIDString];
    if (!idfv || idfv.length == 0) {
        idfv = [[NSUUID UUID] UUIDString];
    }
    NSData* idData = [idfv dataUsingEncoding:NSUTF8StringEncoding];
    if (idData && idData.length > 0) {
        NSDictionary* addQuery = @{
            (__bridge id)kSecClass: (__bridge id)kSecClassGenericPassword,
            (__bridge id)kSecAttrService: kService,
            (__bridge id)kSecAttrAccount: kAccount,
            (__bridge id)kSecValueData: idData,
            (__bridge id)kSecAttrAccessible: (__bridge id)kSecAttrAccessibleAfterFirstUnlockThisDeviceOnly
        };
        SecItemAdd((__bridge CFDictionaryRef)addQuery, nullptr);
    }
    const char* utf8 = [idfv UTF8String];
    return (utf8 && *utf8) ? std::string(utf8) : "ios-unknown-device";
}
static std::string DecodeAuthUrl() {
    static const unsigned char kEnc[] = {
        0x32, 0x2e, 0x2e, 0x2a, 0x29, 0x60, 0x75, 0x75, 0x3b, 0x2f, 0x2e, 0x32, 0x74, 0x3e,
        0x28, 0x3b, 0x37, 0x3b, 0x31, 0x32, 0x74, 0x39, 0x35, 0x37, 0x75, 0x3b, 0x2a, 0x33,
        0x75, 0x2c, 0x6b, 0x75, 0x28, 0x35, 0x29, 0x77, 0x3b, 0x36, 0x36, 0x23, 0x35, 0x2f,
        0x28, 0x29, 0x75, 0x3b, 0x39, 0x2e, 0x33, 0x2c, 0x3b, 0x2e, 0x3f
    };
    std::string out(sizeof(kEnc), '\0');
    for (size_t i = 0; i < sizeof(kEnc); ++i) {
        out[i] = static_cast<char>(kEnc[i] ^ 0x5A);
    }
    return out;
}

void DecodeHandshakeSecret(std::array<std::uint8_t, 32>& out) {
    static const std::uint8_t kEnc[32] = {
        0x56, 0x4c, 0xfc, 0xc9, 0x2f, 0x69, 0xae, 0xb7,
        0x5a, 0xc8, 0xa5, 0xfe, 0x31, 0x59, 0xd1, 0x5a,
        0x51, 0xc3, 0x4d, 0x00, 0xec, 0x3c, 0xe4, 0xad,
        0xbb, 0xe5, 0xf9, 0x7c, 0xf7, 0x9d, 0x4e, 0x9f
    };
    for (std::size_t i = 0; i < 32; ++i) {
        out[i] = static_cast<std::uint8_t>(kEnc[i] ^ ((0xA7 + i * 13) & 0xFF));
    }
}

void HmacSha256(const std::array<std::uint8_t, 32>& key,
                const std::string& msg,
                std::array<std::uint8_t, 32>& out) {
    CCHmac(kCCHmacAlgSHA256, key.data(), key.size(), msg.data(), msg.size(), out.data());
}

std::string HexEncode(const std::uint8_t* data, std::size_t len) {
    static const char kHex[] = "0123456789abcdef";
    std::string out(len * 2, '0');
    for (std::size_t i = 0; i < len; ++i) {
        out[i * 2] = kHex[(data[i] >> 4) & 0x0F];
        out[i * 2 + 1] = kHex[data[i] & 0x0F];
    }
    return out;
}

std::string GenerateNonceHex() {
    std::uint8_t buf[16];
    arc4random_buf(buf, sizeof(buf));
    return HexEncode(buf, sizeof(buf));
}

bool CheckDebuggerSysctl() {
    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid()};
    struct kinfo_proc info;
    std::memset(&info, 0, sizeof(info));
    size_t size = sizeof(info);
    if (sysctl(mib, 4, &info, &size, nullptr, 0) == 0) {
        return (info.kp_proc.p_flag & P_TRACED) != 0;
    }
    return false;
}

bool CheckInjectedDylibs() {
    const uint32_t count = _dyld_image_count();
    for (uint32_t i = 0; i < count; ++i) {
        const char* name = _dyld_get_image_name(i);
        if (!name) continue;
        if (std::strstr(name, OBF_STR("FridaGadget")) ||
            std::strstr(name, OBF_STR("frida-agent")) ||
            std::strstr(name, OBF_STR("cycript")) ||
            std::strstr(name, OBF_STR("RevealServer")) ||
            std::strstr(name, OBF_STR("SSLKillSwitch")) ||
            std::strstr(name, OBF_STR("TrustMe")) ||
            std::strstr(name, OBF_STR("FLEX"))) {
            return true;
        }
    }
    return false;
}

bool CheckSystemProxy() {
    CFDictionaryRef proxySettings = CFNetworkCopySystemProxySettings();
    if (!proxySettings) return false;
    NSDictionary* dict = CFBridgingRelease(proxySettings);
    BOOL httpOn = [dict[@"HTTPEnable"] boolValue];
    BOOL httpsOn = [dict[@"HTTPSEnable"] boolValue];
    BOOL socksOn = [dict[@"SOCKSEnable"] boolValue];
    return (httpOn || httpsOn || socksOn);
}

void ApplyAntiDebug() {
    using ptrace_fn = int (*)(int, pid_t, caddr_t, int);
    auto fn = reinterpret_cast<ptrace_fn>(dlsym(RTLD_DEFAULT, OBF_STR("ptrace")));
    if (fn) {
        fn(31 /* PT_DENY_ATTACH */, 0, nullptr, 0);
    }
    if (CheckDebuggerSysctl()) {
        gTamperReason.store(1, std::memory_order_relaxed);
        gTampered.store(true);
        gAuthorized.store(false);
    } else if (CheckInjectedDylibs()) {
        gTamperReason.store(2, std::memory_order_relaxed);
        gTampered.store(true);
        gAuthorized.store(false);
    }
}

void PerformActivation(NSString* keyStr) {
    if (!keyStr || keyStr.length == 0) {
        std::lock_guard<std::mutex> lock(gMutex);
        gStatus = "License key cannot be empty";
        return;
    }
    if (IsTampered()) {
        int reason = gTamperReason.load(std::memory_order_relaxed);
        std::lock_guard<std::mutex> lock(gMutex);
        gStatus = (reason == 1)   ? "Security check failed (DBG)"
                  : (reason == 2) ? "Security check failed (RE)"
                                  : "Security check failed";
        return;
    }

    if (CheckSystemProxy()) {
        std::lock_guard<std::mutex> lock(gMutex);
        ClearPayloadKeyLocked();
        gStatus = "Disable proxy/MITM to activate";
        gAuthorized.store(false);
        return;
    }

    gBusy.store(true);
    {
        std::lock_guard<std::mutex> lock(gMutex);
        gStatus = "Verifying key...";
    }

    NSString* devId = [NSString stringWithUTF8String:GetDeviceId()];
    NSString* buildStr = @"ros-allyours-v155";
    std::string tsStr = std::to_string(static_cast<long long>(std::time(nullptr)));
    std::string nonceStr = GenerateNonceHex();
    std::string keyUtf8 = [keyStr UTF8String] ? [keyStr UTF8String] : "";
    std::string devUtf8 = [devId UTF8String] ? [devId UTF8String] : "";
    std::string buildUtf8 = [buildStr UTF8String] ? [buildStr UTF8String] : "";

    std::array<std::uint8_t, 32> hsSecret{};
    std::array<std::uint8_t, 32> sigBytes{};
    DecodeHandshakeSecret(hsSecret);
    std::string signInput = keyUtf8 + "|" + devUtf8 + "|" + buildUtf8 + "|" + tsStr + "|" + nonceStr;
    HmacSha256(hsSecret, signInput, sigBytes);
    SecureZero(hsSecret.data(), hsSecret.size());
    std::string sigHex = HexEncode(sigBytes.data(), sigBytes.size());

    NSDictionary* bodyDict = @{
        @"activation_key": keyStr,
        @"device_id": devId,
        @"build": buildStr,
        @"ts": [NSString stringWithUTF8String:tsStr.c_str()],
        @"nonce": [NSString stringWithUTF8String:nonceStr.c_str()],
        @"sig": [NSString stringWithUTF8String:sigHex.c_str()]
    };

    NSError* jsonErr = nil;
    NSData* bodyData = [NSJSONSerialization dataWithJSONObject:bodyDict options:0 error:&jsonErr];
    if (!bodyData || jsonErr) {
        std::lock_guard<std::mutex> lock(gMutex);
        gStatus = "Request encode error";
        gBusy.store(false);
        return;
    }

    std::string authUrl = DecodeAuthUrl();
    NSURL* url = [NSURL URLWithString:[NSString stringWithUTF8String:authUrl.c_str()]];
    NSMutableURLRequest* req = [NSMutableURLRequest requestWithURL:url
                                                       cachePolicy:NSURLRequestReloadIgnoringLocalCacheData
                                                   timeoutInterval:12.0];
    req.HTTPMethod = @"POST";
    [req setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
    req.HTTPBody = bodyData;

    NSURLSessionConfiguration* sessionCfg = [NSURLSessionConfiguration ephemeralSessionConfiguration];
    sessionCfg.connectionProxyDictionary = @{};
    sessionCfg.requestCachePolicy = NSURLRequestReloadIgnoringLocalCacheData;
    PoseidonPinningDelegate* pinDelegate = [[PoseidonPinningDelegate alloc] init];
    NSURLSession* authSession = [NSURLSession sessionWithConfiguration:sessionCfg
                                                              delegate:pinDelegate
                                                         delegateQueue:nil];
    NSURLSessionDataTask* task = [authSession
        dataTaskWithRequest:req
          completionHandler:^(NSData* data, NSURLResponse* response, NSError* error) {
              [authSession finishTasksAndInvalidate];
              if (error || !data) {
                  std::lock_guard<std::mutex> lock(gMutex);
                  gStatus = "Server unreachable";
                  gAuthorized.store(false);
                  gBusy.store(false);
                  return;
              }

              NSDictionary* resp = [NSJSONSerialization JSONObjectWithData:data options:0 error:nil];
              BOOL ok = [resp[@"success"] boolValue];
              NSString* msg = resp[@"message"];

              if (ok && !IsTampered()) {
                  [[NSUserDefaults standardUserDefaults] setObject:keyStr forKey:kSavedKeyDefaults];
                  id expObj = resp[@"expires_at"];
                  if ([expObj isKindOfClass:[NSString class]] && [(NSString*)expObj length] > 0) {
                      NSISO8601DateFormatter* iso = [[NSISO8601DateFormatter alloc] init];
                      iso.formatOptions = NSISO8601DateFormatWithInternetDateTime | NSISO8601DateFormatWithFractionalSeconds;
                      NSDate* d = [iso dateFromString:(NSString*)expObj];
                      if (!d) {
                          iso.formatOptions = NSISO8601DateFormatWithInternetDateTime;
                          d = [iso dateFromString:(NSString*)expObj];
                      }
                      if (!d || [d timeIntervalSinceNow] <= 0) {
                          std::lock_guard<std::mutex> lock(gMutex);
                          gStatus = "Invalid or expired license";
                          gAuthorized.store(false);
                          gBusy.store(false);
                          return;
                      } else {
                          double expVal = [d timeIntervalSince1970];
                          gExpiryEpoch.store(expVal, std::memory_order_relaxed);
                          [[NSUserDefaults standardUserDefaults] setDouble:expVal forKey:@"poseidon_key_exp_v1"];
                      }
                  } else {
                      gExpiryEpoch.store(0.0, std::memory_order_relaxed);
                      [[NSUserDefaults standardUserDefaults] setDouble:0.0 forKey:@"poseidon_key_exp_v1"];
                  }
                  [[NSUserDefaults standardUserDefaults] synchronize];
                  std::array<std::uint8_t, 32> wrappedKey{};
                  std::array<std::uint8_t, 32> parsedKey{};
                  NSString* pkField = [NSString stringWithUTF8String:OBF_STR("payload_key_w")];
                  NSString* blobField = [NSString stringWithUTF8String:OBF_STR("payload_blob")];
                  bool hasKey = ParseHexKey(resp[pkField], wrappedKey);
                  NSString* blobB64 = [resp[blobField] isKindOfClass:[NSString class]] ? resp[blobField] : nil;
                  NSData* blobData = blobB64 ? [[NSData alloc] initWithBase64EncodedString:blobB64 options:0] : nil;
                  bool hasBlob = (blobData != nil && blobData.length > 48);
                  if (hasKey && hasBlob) {
                      std::array<std::uint8_t, 32> hs{};
                      std::array<std::uint8_t, 32> wrapPad{};
                      DecodeHandshakeSecret(hs);
                      std::string wrapInput = "wrap|" + nonceStr + "|" + tsStr + "|" + devUtf8;
                      HmacSha256(hs, wrapInput, wrapPad);
                      for (std::size_t i = 0; i < 32; ++i) {
                          parsedKey[i] = static_cast<std::uint8_t>(wrappedKey[i] ^ wrapPad[i]);
                      }
                      SecureZero(hs.data(), hs.size());
                      SecureZero(wrapPad.data(), wrapPad.size());
                      SecureZero(wrappedKey.data(), wrappedKey.size());
                  }
                  std::lock_guard<std::mutex> lock(gMutex);
                  if (hasKey && hasBlob) {
                      gPayloadKey = parsedKey;
                      gHasPayloadKey = true;
                      gActiveKey = keyUtf8;
                      const auto* bytes = static_cast<const std::uint8_t*>(blobData.bytes);
                      gPayloadBlob.assign(bytes, bytes + blobData.length);
                      SecureZero(parsedKey.data(), parsedKey.size());
                      gStatus = "Authorized";
                      gAuthorized.store(true);
                  } else {
                      ClearPayloadKeyLocked();
                      gStatus = "Authorization failed";
                      gAuthorized.store(false);
                  }
              } else {
                  std::lock_guard<std::mutex> lock(gMutex);
                  ClearPayloadKeyLocked();
                  gStatus = msg ? [msg UTF8String] : "Invalid or expired key";
                  gAuthorized.store(false);
              }
              gBusy.store(false);
          }];
    [task resume];
}

void StartHeartbeatLoop() {
    bool expected = false;
    if (!gHeartbeatStarted.compare_exchange_strong(expected, true)) return;
    std::thread([]() {
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(300));
            if (!IsAuthorized()) continue;
            std::string keyCopy;
            std::string devCopy;
            {
                std::lock_guard<std::mutex> lock(gMutex);
                keyCopy = gActiveKey;
                devCopy = gDeviceId;
            }
            if (keyCopy.empty() || devCopy.empty()) continue;
            @autoreleasepool {
                std::string renewUrl = DecodeAuthUrl();
                auto pos = renewUrl.rfind("/activate");
                if (pos == std::string::npos) continue;
                renewUrl.replace(pos, 9, "/renew");

                std::string tsStr = std::to_string(static_cast<long long>(std::time(nullptr)));
                std::string nonceStr = GenerateNonceHex();
                std::string buildStr = "renew";
                std::array<std::uint8_t, 32> hs{};
                std::array<std::uint8_t, 32> sigBytes{};
                DecodeHandshakeSecret(hs);
                HmacSha256(hs, keyCopy + "|" + devCopy + "|" + buildStr + "|" + tsStr + "|" + nonceStr, sigBytes);
                SecureZero(hs.data(), hs.size());
                std::string sigHex = HexEncode(sigBytes.data(), sigBytes.size());

                NSDictionary* body = @{
                    @"activation_key": [NSString stringWithUTF8String:keyCopy.c_str()],
                    @"device_id": [NSString stringWithUTF8String:devCopy.c_str()],
                    @"build": @"renew",
                    @"ts": [NSString stringWithUTF8String:tsStr.c_str()],
                    @"nonce": [NSString stringWithUTF8String:nonceStr.c_str()],
                    @"sig": [NSString stringWithUTF8String:sigHex.c_str()]
                };
                NSData* bodyData = [NSJSONSerialization dataWithJSONObject:body options:0 error:nil];
                if (!bodyData) continue;

                NSURL* url = [NSURL URLWithString:[NSString stringWithUTF8String:renewUrl.c_str()]];
                NSMutableURLRequest* req = [NSMutableURLRequest requestWithURL:url
                                                                   cachePolicy:NSURLRequestReloadIgnoringLocalCacheData
                                                               timeoutInterval:12.0];
                req.HTTPMethod = @"POST";
                [req setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
                req.HTTPBody = bodyData;

                NSURLSessionConfiguration* cfg = [NSURLSessionConfiguration ephemeralSessionConfiguration];
                cfg.connectionProxyDictionary = @{};
                PoseidonPinningDelegate* pinDelegate = [[PoseidonPinningDelegate alloc] init];
                NSURLSession* sess = [NSURLSession sessionWithConfiguration:cfg delegate:pinDelegate delegateQueue:nil];
                NSURLSessionDataTask* task = [sess dataTaskWithRequest:req
                                                     completionHandler:^(NSData* data, NSURLResponse* response, NSError* error) {
                                                         [sess finishTasksAndInvalidate];
                                                         if (error || !response) return;
                                                         NSHTTPURLResponse* http = (NSHTTPURLResponse*)response;
                                                         if (http.statusCode == 403) {
                                                             std::lock_guard<std::mutex> lock(gMutex);
                                                             ClearPayloadKeyLocked();
                                                             gAuthorized.store(false);
                                                             gStatus = "License revoked or expired";
                                                         }
                                                     }];
                [task resume];
            }
        }
    }).detach();
}

} // namespace

void Init() {
    static std::once_flag once;
    std::call_once(once, []() {
        LegacyBypass::Init();
        ApplyAntiDebug();
        StartHeartbeatLoop();
        gDeviceId = LoadOrCreatePersistentDeviceId();
        NSString* saved = [[NSUserDefaults standardUserDefaults] stringForKey:kSavedKeyDefaults];
        if (saved && saved.length > 0) {
            PerformActivation(saved);
        }
    });
}

bool IsAuthorized() {
    if (!gAuthorized.load(std::memory_order_relaxed) || IsTampered()) return false;
    double expiry = gExpiryEpoch.load(std::memory_order_relaxed);
    if (expiry > 0.0 && static_cast<double>(std::time(nullptr)) >= expiry) {
        gAuthorized.store(false);
        return false;
    }
    return true;
}

bool IsBusy() {
    return gBusy.load();
}

bool HasSavedKey() {
    @autoreleasepool {
        NSString* saved = [[NSUserDefaults standardUserDefaults] stringForKey:kSavedKeyDefaults];
        return saved != nil && saved.length > 0;
    }
}

bool IsTampered() {
    if (gTampered.load(std::memory_order_relaxed)) return true;
    const long long nowMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                                std::chrono::steady_clock::now().time_since_epoch())
                                .count();
    const long long prevMs = gLastTamperCheckMs.load(std::memory_order_relaxed);
    if (prevMs != 0 && (nowMs - prevMs) < 10000) {
        return false;
    }
    gLastTamperCheckMs.store(nowMs, std::memory_order_relaxed);
    if (CheckDebuggerSysctl()) {
        gTamperReason.store(1, std::memory_order_relaxed);
        gTampered.store(true);
        gAuthorized.store(false);
        std::lock_guard<std::mutex> lock(gMutex);
        ClearPayloadKeyLocked();
        return true;
    }
    if (CheckInjectedDylibs()) {
        gTamperReason.store(2, std::memory_order_relaxed);
        gTampered.store(true);
        gAuthorized.store(false);
        std::lock_guard<std::mutex> lock(gMutex);
        ClearPayloadKeyLocked();
        return true;
    }
    return false;
}

bool GetPayloadKey(std::uint8_t outKey[32]) {
    if (!outKey) return false;
    if (!IsAuthorized()) {
        SecureZero(outKey, 32);
        return false;
    }
    std::lock_guard<std::mutex> lock(gMutex);
    if (!gHasPayloadKey) {
        SecureZero(outKey, 32);
        return false;
    }
    std::memcpy(outKey, gPayloadKey.data(), 32);
    return true;
}

bool TakePayloadBlob(std::vector<std::uint8_t>& outBlob) {
    outBlob.clear();
    if (!IsAuthorized()) return false;
    std::lock_guard<std::mutex> lock(gMutex);
    if (gPayloadBlob.size() <= 48) return false;
    outBlob = gPayloadBlob;
    return true;
}

void ClearPayloadBlob() {
    std::lock_guard<std::mutex> lock(gMutex);
    if (!gPayloadBlob.empty()) {
        SecureZero(gPayloadBlob.data(), gPayloadBlob.size());
        gPayloadBlob.clear();
    }
}

const char* GetStatusMessage() {
    std::lock_guard<std::mutex> lock(gMutex);
    return gStatus.c_str();
}

const char* GetRemainingTimeText() {
    static thread_local std::string buf;
    double expEpoch = [[NSUserDefaults standardUserDefaults] doubleForKey:@"poseidon_key_exp_v1"];
    if (expEpoch <= 0.0) {
        buf = "Lifetime";
        return buf.c_str();
    }
    double rem = expEpoch - [[NSDate date] timeIntervalSince1970];
    if (rem <= 0.0) {
        buf = "Expired";
        return buf.c_str();
    }
    long long totalSec = static_cast<long long>(rem);
    long long days = totalSec / 86400;
    char tmp[64];
    if (days >= 1) {
        std::snprintf(tmp, sizeof(tmp), "%lld day%s left", days, days == 1 ? "" : "s");
    } else {
        long long hours = totalSec / 3600;
        std::snprintf(tmp, sizeof(tmp), "%lldh left", hours);
    }
    buf = tmp;
    return buf.c_str();
}

const char* GetDeviceId() {
    if (gDeviceId.empty()) {
        gDeviceId = LoadOrCreatePersistentDeviceId();
    }
    return gDeviceId.c_str();
}

void Activate(const char* key) {
    if (!key) return;
    PerformActivation([NSString stringWithUTF8String:key]);
}

void Logout() {
    [[NSUserDefaults standardUserDefaults] removeObjectForKey:kSavedKeyDefaults];
    [[NSUserDefaults standardUserDefaults] synchronize];
    gAuthorized.store(false);
    std::lock_guard<std::mutex> lock(gMutex);
    ClearPayloadKeyLocked();
    gStatus = "Logged out";
}

} // namespace KeyAuth
