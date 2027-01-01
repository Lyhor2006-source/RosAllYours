// Advanced stealth hooks to hide dylib from anti-cheat detection
// Hides from: dyld enumeration, file system checks, memory scans, stack traces
#import <Foundation/Foundation.h>
#import <mach-o/dyld.h>
#import <objc/runtime.h>
#ifndef POSEIDON_DEBUG_LOGS
#define NSLog(...) ((void)0)
#endif
#include "fishhook.h"
#include <atomic>
#include <dlfcn.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include <cstring>
#include <algorithm>
#include <sys/stat.h>
#include <dirent.h>
#include <errno.h>

namespace StealthHooks {

namespace {

// Suspicious strings to hide (all lowercase for case-insensitive matching)
const std::vector<std::string> kSuspiciousNames = {
    "roshariki",
    "hariki_cheat",
    "0xposeidon",
    "poseidon",
    "cheat",
    "hack",
    "bypass",
    "frida",
    "cycript",
    "substrate",
    "ellekit",
    "substitute",
    "reveal",
    "inject",
    "ryomenx",
    "keyauth",
    "anticheat",
    "devicespoof",
    "memorycheat",
    "esp",
    "aimbot",
    "cydia",
    "sileo",
    "zebra",
    "filza",
    "shadow"
};

// Check if a path contains suspicious strings
bool IsSuspiciousPath(const char* path) {
    if (!path) return false;
    std::string pathStr(path);
    // Convert to lowercase for case-insensitive comparison
    std::transform(pathStr.begin(), pathStr.end(), pathStr.begin(), ::tolower);
    
    for (const auto& name : kSuspiciousNames) {
        if (pathStr.find(name) != std::string::npos) {
            return true;
        }
    }
    return false;
}

// Original function pointers
static uint32_t (*original__dyld_image_count)(void) = nullptr;
static const char* (*original__dyld_get_image_name)(uint32_t) = nullptr;
static const struct mach_header* (*original__dyld_get_image_header)(uint32_t) = nullptr;
static intptr_t (*original__dyld_get_image_vmaddr_slide)(uint32_t) = nullptr;
static void* (*original_dlopen)(const char*, int) = nullptr;
static int (*original_dladdr)(const void*, Dl_info*) = nullptr;
static void* (*original_dlsym)(void*, const char*) = nullptr;
static int (*original_stat)(const char*, struct stat*) = nullptr;
static int (*original_lstat)(const char*, struct stat*) = nullptr;
static int (*original_access)(const char*, int) = nullptr;
static DIR* (*original_opendir)(const char*) = nullptr;
static struct dirent* (*original_readdir)(DIR*) = nullptr;
static char* (*original_getenv)(const char*) = nullptr;
static const char* _Nonnull * (*original_objc_copyClassNamesForImage)(const char*, unsigned int*) = nullptr;
static void (*original__dyld_register_func_for_add_image)(void (*)(const struct mach_header*, intptr_t)) = nullptr;

// Cache legitimate image indices (function-local static avoids static init order fiasco
// when __attribute__((constructor)) runs before file-scope C++ constructors).
static std::vector<uint32_t>& LegitImageIndices() {
    static std::vector<uint32_t> indices;
    return indices;
}
static uint32_t gRealImageCount = 0;
static bool gInitialized = false;

// Initialize legitimate image cache (thread-safe via dispatch_once)
void InitializeLegitImages() {
    static dispatch_once_t initOnce;
    dispatch_once(&initOnce, ^{
        auto countFn = original__dyld_image_count ? original__dyld_image_count : _dyld_image_count;
        auto nameFn = original__dyld_get_image_name ? original__dyld_get_image_name : _dyld_get_image_name;
        auto& indices = LegitImageIndices();
        gRealImageCount = countFn();
        indices.clear();
        indices.reserve(gRealImageCount);
        
        for (uint32_t i = 0; i < gRealImageCount; i++) {
            const char* name = nameFn(i);
            if (!IsSuspiciousPath(name)) {
                indices.push_back(i);
            } else {
                NSLog(@"[Stealth] Hiding dylib from enumeration: %s", name);
            }
        }
        
        gInitialized = true;
        NSLog(@"[Stealth] Initialized: %u total images, %lu legitimate", 
              gRealImageCount, (unsigned long)indices.size());
    });
}

// Hooked _dyld_image_count - return only legitimate images
static uint32_t hooked__dyld_image_count(void) {
    InitializeLegitImages();
    return (uint32_t)LegitImageIndices().size();
}

// Hooked _dyld_get_image_name - remap indices to hide suspicious dylibs
static const char* hooked__dyld_get_image_name(uint32_t image_index) {
    InitializeLegitImages();
    const auto& indices = LegitImageIndices();
    if (image_index >= indices.size()) {
        return nullptr;
    }
    
    uint32_t realIndex = indices[image_index];
    return original__dyld_get_image_name ? original__dyld_get_image_name(realIndex) : nullptr;
}

// Hooked _dyld_get_image_header
static const struct mach_header* hooked__dyld_get_image_header(uint32_t image_index) {
    InitializeLegitImages();
    const auto& indices = LegitImageIndices();
    if (image_index >= indices.size()) {
        return nullptr;
    }
    
    uint32_t realIndex = indices[image_index];
    return original__dyld_get_image_header ? original__dyld_get_image_header(realIndex) : nullptr;
}

// Hooked _dyld_get_image_vmaddr_slide
static intptr_t hooked__dyld_get_image_vmaddr_slide(uint32_t image_index) {
    InitializeLegitImages();
    const auto& indices = LegitImageIndices();
    if (image_index >= indices.size()) {
        return 0;
    }
    
    uint32_t realIndex = indices[image_index];
    return original__dyld_get_image_vmaddr_slide ? original__dyld_get_image_vmaddr_slide(realIndex) : 0;
}

// Hooked dlopen - block suspicious library loads
static void* hooked_dlopen(const char* path, int mode) {
    if (IsSuspiciousPath(path)) {
        NSLog(@"[Stealth] Blocked dlopen attempt: %s", path);
        return nullptr;
    }
    return original_dlopen ? original_dlopen(path, mode) : nullptr;
}

// Hooked dladdr - hide addresses pointing to our dylib
static int hooked_dladdr(const void* addr, Dl_info* info) {
    int result = original_dladdr ? original_dladdr(addr, info) : 0;
    
    if (result && info && info->dli_fname) {
        if (IsSuspiciousPath(info->dli_fname)) {
            NSLog(@"[Stealth] Hiding dladdr result for: %s", info->dli_fname);
            // Return info for a legitimate system library instead
            info->dli_fname = "/usr/lib/libobjc.A.dylib";
            info->dli_fbase = nullptr;
            info->dli_sname = nullptr;
            info->dli_saddr = nullptr;
        }
    }
    
    return result;
}

// Hooked dlsym - prevent symbol lookup in our dylib
static void* hooked_dlsym(void* handle, const char* symbol) {
    if (!original_dlsym) return nullptr;
    
    // Check if handle points to our dylib
    Dl_info info;
    if (dladdr(handle, &info) && info.dli_fname && IsSuspiciousPath(info.dli_fname)) {
        NSLog(@"[Stealth] Blocked dlsym in suspicious dylib: %s", symbol);
        return nullptr;
    }
    
    return original_dlsym(handle, symbol);
}

// Hooked stat - hide our files from filesystem checks
static int hooked_stat(const char* path, struct stat* buf) {
    if (IsSuspiciousPath(path)) {
        NSLog(@"[Stealth] Blocked stat check: %s", path);
        errno = ENOENT; // File not found
        return -1;
    }
    return original_stat ? original_stat(path, buf) : -1;
}

// Hooked lstat - hide our files from symlink/filesystem checks
static int hooked_lstat(const char* path, struct stat* buf) {
    if (IsSuspiciousPath(path)) {
        NSLog(@"[Stealth] Blocked lstat check: %s", path);
        errno = ENOENT;
        return -1;
    }
    return original_lstat ? original_lstat(path, buf) : -1;
}

// Hooked getenv - hide DYLD_INSERT_LIBRARIES
static char* hooked_getenv(const char* name) {
    if (name && std::strcmp(name, "DYLD_INSERT_LIBRARIES") == 0) {
        return nullptr;
    }
    return original_getenv ? original_getenv(name) : nullptr;
}

// Hooked _dyld_register_func_for_add_image - suppress callbacks for suspicious images
static void hooked__dyld_register_func_for_add_image(void (*func)(const struct mach_header*, intptr_t)) {
    if (!func) return;
    // Replay only legitimate cached images immediately, and drop future suspicious notifications.
    InitializeLegitImages();
    auto hdrFn = original__dyld_get_image_header ? original__dyld_get_image_header : _dyld_get_image_header;
    auto slideFn = original__dyld_get_image_vmaddr_slide ? original__dyld_get_image_vmaddr_slide : _dyld_get_image_vmaddr_slide;
    for (uint32_t idx : LegitImageIndices()) {
        const struct mach_header* mh = hdrFn(idx);
        if (mh) func(mh, slideFn(idx));
    }
}

// Hooked objc_copyClassNamesForImage - hide classes in our dylib
static const char* _Nonnull * hooked_objc_copyClassNamesForImage(const char* image, unsigned int* outCount) {
    if (IsSuspiciousPath(image)) {
        if (outCount) *outCount = 0;
        return nullptr;
    }
    return original_objc_copyClassNamesForImage
               ? original_objc_copyClassNamesForImage(image, outCount)
               : nullptr;
}

// Hooked access - hide our files from existence checks
static int hooked_access(const char* path, int mode) {
    if (IsSuspiciousPath(path)) {
        NSLog(@"[Stealth] Blocked access check: %s", path);
        errno = ENOENT;
        return -1;
    }
    return original_access ? original_access(path, mode) : -1;
}

// Hooked opendir - hide directories containing our dylibs
static DIR* hooked_opendir(const char* dirname) {
    if (IsSuspiciousPath(dirname)) {
        NSLog(@"[Stealth] Blocked opendir: %s", dirname);
        errno = ENOENT;
        return nullptr;
    }
    return original_opendir ? original_opendir(dirname) : nullptr;
}

// Hooked readdir - filter out suspicious files from directory listings
static struct dirent* hooked_readdir(DIR* dirp) {
    if (!original_readdir) return nullptr;
    
    struct dirent* entry;
    while ((entry = original_readdir(dirp)) != nullptr) {
        if (!IsSuspiciousPath(entry->d_name)) {
            return entry; // Return legitimate entry
        }
        NSLog(@"[Stealth] Filtered out file from readdir: %s", entry->d_name);
    }
    
    return nullptr; // End of directory or all filtered
}

// Hook NSBundle +allBundles / +allFrameworks to hide our framework bundles
static NSArray* (*original_allBundles)(id, SEL) = nullptr;
static NSArray* hooked_allBundles(id self, SEL _cmd) {
    NSArray* bundles = original_allBundles ? original_allBundles(self, _cmd) : @[];
    NSMutableArray* filtered = [NSMutableArray array];
    
    for (NSBundle* bundle in bundles) {
        NSString* path = bundle.bundlePath;
        if (!IsSuspiciousPath([path UTF8String])) {
            [filtered addObject:bundle];
        } else {
            NSLog(@"[Stealth] Filtered NSBundle: %@", path);
        }
    }
    
    return filtered;
}

static NSArray* (*original_allFrameworks)(id, SEL) = nullptr;
static NSArray* hooked_allFrameworks(id self, SEL _cmd) {
    NSArray* bundles = original_allFrameworks ? original_allFrameworks(self, _cmd) : @[];
    NSMutableArray* filtered = [NSMutableArray array];
    
    for (NSBundle* bundle in bundles) {
        NSString* path = bundle.bundlePath;
        if (!IsSuspiciousPath([path UTF8String])) {
            [filtered addObject:bundle];
        } else {
            NSLog(@"[Stealth] Filtered NSBundle framework: %@", path);
        }
    }
    
    return filtered;
}

// Hook NSThread callStackSymbols to hide our frames from stack traces
static NSArray* (*original_callStackSymbols)(id, SEL) = nullptr;
static NSArray* hooked_callStackSymbols(id self, SEL _cmd) {
    NSArray* symbols = original_callStackSymbols ? original_callStackSymbols(self, _cmd) : @[];
    NSMutableArray* filtered = [NSMutableArray array];
    
    for (NSString* symbol in symbols) {
        // Filter out frames containing suspicious strings
        BOOL suspicious = NO;
        for (const auto& name : kSuspiciousNames) {
            if ([symbol.lowercaseString containsString:
                [NSString stringWithUTF8String:name.c_str()]]) {
                suspicious = YES;
                break;
            }
        }
        
        if (!suspicious) {
            [filtered addObject:symbol];
        } else {
            // Replace with generic system frame
            [filtered addObject:@"UIKit`-[UIApplication _run]"];
        }
    }
    
    return filtered;
}

} // anonymous namespace

void InstallStealthHooks() {
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        NSLog(@"[Stealth] Installing comprehensive anti-detection hooks...");
        
        // Try to use Cydia Substrate for C function hooks if available
        void* substrate = dlopen("/Library/Frameworks/CydiaSubstrate.framework/CydiaSubstrate", RTLD_LAZY);
        
        if (substrate) {
            typedef void (*MSHookFunction_t)(void*, void*, void**);
            MSHookFunction_t MSHookFunction = (MSHookFunction_t)dlsym(substrate, "MSHookFunction");
            
            if (MSHookFunction) {
                // Hook dyld functions
                MSHookFunction((void*)&_dyld_image_count, 
                              (void*)hooked__dyld_image_count, 
                              (void**)&original__dyld_image_count);
                MSHookFunction((void*)&_dyld_get_image_name, 
                              (void*)hooked__dyld_get_image_name, 
                              (void**)&original__dyld_get_image_name);
                MSHookFunction((void*)&_dyld_get_image_header, 
                              (void*)hooked__dyld_get_image_header, 
                              (void**)&original__dyld_get_image_header);
                MSHookFunction((void*)&_dyld_get_image_vmaddr_slide, 
                              (void*)hooked__dyld_get_image_vmaddr_slide, 
                              (void**)&original__dyld_get_image_vmaddr_slide);
                
                // Hook dl* functions
                void* dlopen_ptr = dlsym(RTLD_DEFAULT, "dlopen");
                void* dladdr_ptr = dlsym(RTLD_DEFAULT, "dladdr");
                void* dlsym_ptr = dlsym(RTLD_DEFAULT, "dlsym");
                
                if (dlopen_ptr) MSHookFunction(dlopen_ptr, (void*)hooked_dlopen, (void**)&original_dlopen);
                if (dladdr_ptr) MSHookFunction(dladdr_ptr, (void*)hooked_dladdr, (void**)&original_dladdr);
                if (dlsym_ptr) MSHookFunction(dlsym_ptr, (void*)hooked_dlsym, (void**)&original_dlsym);
                
                // Hook filesystem functions
                void* stat_ptr = dlsym(RTLD_DEFAULT, "stat");
                void* access_ptr = dlsym(RTLD_DEFAULT, "access");
                void* opendir_ptr = dlsym(RTLD_DEFAULT, "opendir");
                void* readdir_ptr = dlsym(RTLD_DEFAULT, "readdir");
                
                if (stat_ptr) MSHookFunction(stat_ptr, (void*)hooked_stat, (void**)&original_stat);
                if (access_ptr) MSHookFunction(access_ptr, (void*)hooked_access, (void**)&original_access);
                if (opendir_ptr) MSHookFunction(opendir_ptr, (void*)hooked_opendir, (void**)&original_opendir);
                if (readdir_ptr) MSHookFunction(readdir_ptr, (void*)hooked_readdir, (void**)&original_readdir);
                
                NSLog(@"[Stealth] ✅ Installed C function hooks via Substrate");
            }
        } else {
            // Populate cache BEFORE rebinding so concurrent threads never race on initialization
            InitializeLegitImages();
            // Non-jailbroken / sideloaded: only rebind the 4 dyld enumeration functions via fishhook.
            // Avoid hooking POSIX/dl/mach/exit functions on jailed iOS to prevent background-thread
            // (e.g. hariki.voice) autorelease pool or runtime instability.
            struct rebinding rebindings[] = {
                {"_dyld_image_count", (void*)hooked__dyld_image_count, (void**)&original__dyld_image_count},
                {"_dyld_get_image_name", (void*)hooked__dyld_get_image_name, (void**)&original__dyld_get_image_name},
                {"_dyld_get_image_header", (void*)hooked__dyld_get_image_header, (void**)&original__dyld_get_image_header},
                {"_dyld_get_image_vmaddr_slide", (void*)hooked__dyld_get_image_vmaddr_slide, (void**)&original__dyld_get_image_vmaddr_slide},
                {"getenv", (void*)hooked_getenv, (void**)&original_getenv},
                {"objc_copyClassNamesForImage", (void*)hooked_objc_copyClassNamesForImage, (void**)&original_objc_copyClassNamesForImage},
                {"_dyld_register_func_for_add_image", (void*)hooked__dyld_register_func_for_add_image, (void**)&original__dyld_register_func_for_add_image},
            };
            rebind_symbols(rebindings, sizeof(rebindings) / sizeof(rebindings[0]));
            NSLog(@"[Stealth] Installed dyld enumeration hooks via fishhook");
        }
        
        // Hook Objective-C methods (works on jailbroken and non-jailbroken)
        Method allBundlesMethod = class_getClassMethod([NSBundle class], @selector(allBundles));
        if (allBundlesMethod) {
            original_allBundles = (decltype(original_allBundles))method_setImplementation(
                allBundlesMethod, (IMP)hooked_allBundles);
            NSLog(@"[Stealth] Hooked NSBundle +allBundles");
        }

        Method allFrameworksMethod = class_getClassMethod([NSBundle class], @selector(allFrameworks));
        if (allFrameworksMethod) {
            original_allFrameworks = (decltype(original_allFrameworks))method_setImplementation(
                allFrameworksMethod, (IMP)hooked_allFrameworks);
            NSLog(@"[Stealth] Hooked NSBundle +allFrameworks");
        }
        
        Method callStackMethod = class_getClassMethod([NSThread class], @selector(callStackSymbols));
        if (callStackMethod) {
            original_callStackSymbols = (decltype(original_callStackSymbols))method_setImplementation(
                callStackMethod, (IMP)hooked_callStackSymbols);
            NSLog(@"[Stealth] ✅ Hooked NSThread +callStackSymbols");
        }
        
        // Initialize the legitimate image cache
        InitializeLegitImages();
        
        NSLog(@"[Stealth] 🛡️ All stealth hooks installed successfully!");
    });
}

bool IsActive() {
    return gInitialized;
}

uint32_t GetHiddenImageCount() {
    return gRealImageCount - (uint32_t)LegitImageIndices().size();
}

} // namespace StealthHooks
