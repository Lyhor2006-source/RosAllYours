// Robust exit/terminate hooks to prevent anti-cheat forced disconnects
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#include "fishhook.h"
#ifndef POSEIDON_DEBUG_LOGS
#define NSLog(...) ((void)0)
#endif
#include <dlfcn.h>
#include <atomic>

// Optional: Try to load CydiaSubstrate if available
// Not required for ObjC method swizzling

namespace ExitHooks {

static std::atomic<int> gBlockedExits{0};

// Store original function pointers
static void (*original_exit)(int) = nullptr;
static void (*original__exit)(int) = nullptr;
static void (*original_abort)(void) = nullptr;

// Hooked exit
static void hooked_exit(int status) {
    gBlockedExits.fetch_add(1, std::memory_order_relaxed);
    NSLog(@"[RosHariki] ⛔ Blocked exit(%d) - Anti-cheat attempted to quit app", status);
    
    // Show a toast notification to user
    dispatch_async(dispatch_get_main_queue(), ^{
        UIWindow* keyWindow = [[UIApplication sharedApplication] keyWindow];
        UIViewController* rootVC = keyWindow.rootViewController;
        if (rootVC) {
            UIAlertController* alert = [UIAlertController 
                alertControllerWithTitle:@"🛡️ Protection Active"
                message:@"Blocked anti-cheat quit attempt"
                preferredStyle:UIAlertControllerStyleAlert];
            [alert addAction:[UIAlertAction actionWithTitle:@"OK" 
                style:UIAlertActionStyleDefault handler:nil]];
            [rootVC presentViewController:alert animated:YES completion:nil];
        }
    });
    
    // Don't call original_exit - keep app running
}

// Hooked _exit
static void hooked__exit(int status) {
    gBlockedExits.fetch_add(1, std::memory_order_relaxed);
    NSLog(@"[RosHariki] ⛔ Blocked _exit(%d) - Anti-cheat bypass active", status);
    // Don't call original__exit
}

// Hooked abort
static void hooked_abort(void) {
    gBlockedExits.fetch_add(1, std::memory_order_relaxed);
    NSLog(@"[RosHariki] ⛔ Blocked abort() - Anti-cheat bypass active");
    // Don't call original_abort
}

void InstallHooks() {
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        // Try to use Cydia Substrate if available
        void* substrate = dlopen("/Library/Frameworks/CydiaSubstrate.framework/CydiaSubstrate", RTLD_LAZY);
        
        if (substrate) {
            // CydiaSubstrate available (jailbroken)
            typedef void (*MSHookFunction_t)(void*, void*, void**);
            MSHookFunction_t MSHookFunction = (MSHookFunction_t)dlsym(substrate, "MSHookFunction");
            
            if (MSHookFunction) {
                void* exit_ptr = dlsym(RTLD_DEFAULT, "exit");
                void* _exit_ptr = dlsym(RTLD_DEFAULT, "_exit");
                void* abort_ptr = dlsym(RTLD_DEFAULT, "abort");
                
                if (exit_ptr) {
                    MSHookFunction(exit_ptr, (void*)hooked_exit, (void**)&original_exit);
                    NSLog(@"[RosHariki] ✅ Hooked exit() via MSHookFunction");
                }
                if (_exit_ptr) {
                    MSHookFunction(_exit_ptr, (void*)hooked__exit, (void**)&original__exit);
                    NSLog(@"[RosHariki] ✅ Hooked _exit() via MSHookFunction");
                }
                if (abort_ptr) {
                    MSHookFunction(abort_ptr, (void*)hooked_abort, (void**)&original_abort);
                    NSLog(@"[RosHariki] ✅ Hooked abort() via MSHookFunction");
                }
            }
        } else {
            // Non-jailbroken / sideloaded: avoid fishhook on exit/_exit/abort
            // (HK kick/exit handlers are patched statically in the IPA).
            NSLog(@"[RosHariki] Running without Substrate - static IPA exit patches active");
        }
    });
}

int GetBlockedCount() {
    return gBlockedExits.load(std::memory_order_relaxed);
}

} // namespace ExitHooks
