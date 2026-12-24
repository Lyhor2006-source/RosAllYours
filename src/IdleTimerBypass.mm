/*
 * IdleTimerBypass.mm
 * Runtime hook for UIApplication.setIdleTimerDisabled: to prevent lobby idle detection
 * 
 * This hooks the iOS idle timer API to always keep it disabled, preventing
 * the "ROS Hariki could not be verified" alert that appears after 2-3 minutes
 * of inactivity in the lobby.
 */

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <objc/runtime.h>
#ifndef POSEIDON_DEBUG_LOGS
#define NSLog(...) ((void)0)
#endif
#import "../third_party/fishhook/fishhook.h"

static BOOL g_forceIdleTimerDisabled = YES;
static NSTimer *g_idleMonitorTimer = nil;

// Original method pointer
static void (*original_setIdleTimerDisabled)(id, SEL, BOOL) = NULL;

// Hooked implementation
static void hooked_setIdleTimerDisabled(id self, SEL _cmd, BOOL disabled) {
    // Always force YES to keep idle timer disabled
    BOOL forcedValue = g_forceIdleTimerDisabled ? YES : disabled;
    
    if (disabled != forcedValue) {
        NSLog(@"[IdleTimerBypass] setIdleTimerDisabled:%d -> FORCED to %d", disabled, forcedValue);
    }
    
    // Call original with forced value
    if (original_setIdleTimerDisabled) {
        original_setIdleTimerDisabled(self, _cmd, forcedValue);
    }
}

// Monitor and enforce idle timer state
static void startIdleTimerMonitor() {
    if (g_idleMonitorTimer) return;
    
    NSLog(@"[IdleTimerBypass] Starting idle timer monitor (checks every 5 seconds)");
    
    g_idleMonitorTimer = [NSTimer scheduledTimerWithTimeInterval:5.0
                                                         repeats:YES
                                                           block:^(NSTimer * _Nonnull timer) {
        @try {
            UIApplication *app = [UIApplication sharedApplication];
            if (app && g_forceIdleTimerDisabled) {
                BOOL current = app.idleTimerDisabled;
                if (!current) {
                    NSLog(@"[IdleTimerBypass] ⚠️ Idle timer was re-enabled! Forcing back to disabled");
                    app.idleTimerDisabled = YES;
                }
            }
        } @catch (NSException *exception) {
            NSLog(@"[IdleTimerBypass] Exception in monitor: %@", exception);
        }
    }];
}

// Initialize idle timer bypass
void initIdleTimerBypass() {
    NSLog(@"");
    NSLog(@"========================================");
    NSLog(@"[IdleTimerBypass] Initializing...");
    NSLog(@"========================================");
    
    // Hook UIApplication.setIdleTimerDisabled:
    Class uiAppClass = [UIApplication class];
    if (!uiAppClass) {
        NSLog(@"[IdleTimerBypass] ❌ ERROR: Could not find UIApplication class");
        return;
    }
    
    SEL sel = @selector(setIdleTimerDisabled:);
    Method method = class_getInstanceMethod(uiAppClass, sel);
    
    if (method) {
        // Save original implementation
        original_setIdleTimerDisabled = (void (*)(id, SEL, BOOL))method_getImplementation(method);
        
        // Replace with hooked implementation
        method_setImplementation(method, (IMP)hooked_setIdleTimerDisabled);
        
        NSLog(@"[IdleTimerBypass] ✅ Successfully hooked setIdleTimerDisabled:");
    } else {
        NSLog(@"[IdleTimerBypass] ❌ ERROR: Could not find setIdleTimerDisabled: method");
        return;
    }
    
    // Start after a delay to ensure app is ready
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(2.0 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
        NSLog(@"[IdleTimerBypass] Activating idle timer bypass...");
        
        // Force set idle timer disabled
        UIApplication *app = [UIApplication sharedApplication];
        if (app) {
            app.idleTimerDisabled = YES;
            NSLog(@"[IdleTimerBypass] ✅ Set idleTimerDisabled = YES on UIApplication");
        }
        
        // Start monitoring
        startIdleTimerMonitor();
        
        NSLog(@"");
        NSLog(@"========================================");
        NSLog(@"[IdleTimerBypass] ✅ FULLY ACTIVE");
        NSLog(@"   • Idle timer hook: INSTALLED");
        NSLog(@"   • Monitor: RUNNING");
        NSLog(@"   • Status: BYPASSED");
        NSLog(@"========================================");
        NSLog(@"");
    });
}

// Constructor - called when dylib loads
__attribute__((constructor))
static void IdleTimerBypass_Constructor() {
    @autoreleasepool {
        initIdleTimerBypass();
    }
}
