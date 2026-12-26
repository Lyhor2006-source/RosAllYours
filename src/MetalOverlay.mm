#import "MetalOverlay.h"
#import "AntiCheatBypass.h"
#import "CaptureContainerView.h"
#import "DeviceIdSpoofer.h"
#import "KeyAuth.h"

#import <QuartzCore/QuartzCore.h>
#import <objc/runtime.h>

#include "CheatConfig.h"
#include "ESPRenderer.h"
#include "PythonBridge.h"
#include "imgui.h"
#include "imgui_impl_metal.h"
#include "ui/MenuUi.h"
#include "ui/Theme.h"
#include "ui/UiBridge.h"
#include "ui/UiModel.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <string>

namespace Poseidon {
static CheatConfig gConfig;
CheatConfig& GetConfig() { return gConfig; }
} // namespace Poseidon

static ui::UiModel gPoseidonModel;
static ui::LogBuffer gPoseidonLog;

namespace ui {

std::string ReadClipboardText() {
    @autoreleasepool {
        NSString* clip = [UIPasteboard generalPasteboard].string;
        if (!clip || clip.length == 0) return {};
        NSString* trimmed = [clip stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceAndNewlineCharacterSet]];
        return trimmed.UTF8String ? std::string(trimmed.UTF8String) : std::string();
    }
}

void WriteClipboardText(const char* text) {
    if (!text) return;
    @autoreleasepool {
        [UIPasteboard generalPasteboard].string = [NSString stringWithUTF8String:text];
    }
}

void SaveUiPreferences(const UiModel& m) {
    @autoreleasepool {
        NSDictionary* dict = @{
            @"masterAim": @(m.masterAim),
            @"aimLock": @(m.aimLock),
            @"triggerMode": @(m.triggerMode),
            @"silentAim": @(m.silentAim),
            @"silent360": @(m.silent360),
            @"aimSilent360Target": @(m.aimSilent360Target),
            @"silentDistance": @(m.silentDistance),
            @"fov": @(m.fov),
            @"aimRange": @(m.aimRange),
            @"aimAssist": @(m.aimAssist),
            @"visibleCheck": @(m.visibleCheck),
            @"ignoreKnocked": @(m.ignoreKnocked),
            @"targetBots": @(m.targetBots),
            @"fovCircle": @(m.fovCircle),
            @"aimLine": @(m.aimLine),
            @"targetBone": @(m.targetBone),
            @"espMaster": @(m.espMaster),
            @"espLines": @(m.espLines),
            @"espShowBox": @(m.espShowBox),
            @"espSkeleton": @(m.espSkeleton),
            @"espHealthBar": @(m.espHealthBar),
            @"espPlayerName": @(m.espPlayerName),
            @"espDistance": @(m.espDistance),
            @"espEdgeArrows": @(m.espEdgeArrows),
            @"espEnemyCount": @(m.espEnemyCount),
            @"espSpectatorCount": @(m.espSpectatorCount),
            @"showFlyIcon": @(m.showFlyIcon),
            @"spectatorX": @(m.spectatorX),
            @"spectatorY": @(m.spectatorY),
            @"flyHudX": @(m.flyHudX),
            @"flyHudY": @(m.flyHudY),
            @"espXRay": @(m.espXRay),
            @"espBoxStyle": @(m.espBoxStyle),
            @"espLineOrigin": @(m.espLineOrigin),
            @"espLineHeight": @(m.espLineHeight),
            @"espHideBots": @(m.espHideBots),
            @"espRange": @(m.espRange),
            @"screenCrosshair": @(m.screenCrosshair),
            @"hideInRecordings": @(m.hideInRecordings),
            @"hitEffectMode": @(m.hitEffectMode),
        };
        [[NSUserDefaults standardUserDefaults] setObject:dict forKey:@"PoseidonHarikiPrefsV2"];
        [[NSUserDefaults standardUserDefaults] synchronize];
    }
}

bool LoadUiPreferences(UiModel& m) {
    @autoreleasepool {
        NSDictionary* dict = [[NSUserDefaults standardUserDefaults] dictionaryForKey:@"PoseidonHarikiPrefsV2"];
        if (![dict isKindOfClass:[NSDictionary class]]) return false;
        auto readBool = [&](NSString* k, bool& dst) {
            id v = dict[k];
            if ([v respondsToSelector:@selector(boolValue)]) dst = [v boolValue];
        };
        auto readInt = [&](NSString* k, int& dst) {
            id v = dict[k];
            if ([v respondsToSelector:@selector(intValue)]) dst = [v intValue];
        };
        auto readFloat = [&](NSString* k, float& dst) {
            id v = dict[k];
            if ([v respondsToSelector:@selector(floatValue)]) dst = [v floatValue];
        };
        readBool(@"masterAim", m.masterAim);
        readBool(@"aimLock", m.aimLock);
        readInt(@"triggerMode", m.triggerMode);
        readBool(@"silentAim", m.silentAim);
        readBool(@"silent360", m.silent360);
        readBool(@"aimSilent360Target", m.aimSilent360Target);
        // Older preferences allowed several selection modes at once.
        if (m.silentAim) {
            m.silent360 = false;
            m.aimSilent360Target = false;
            m.aimSilentTargetId = 0;
        } else if (m.silent360) {
            m.aimSilent360Target = false;
            m.aimSilentTargetId = 0;
        }
        readFloat(@"silentDistance", m.silentDistance);
        readFloat(@"fov", m.fov);
        readFloat(@"aimRange", m.aimRange);
        readFloat(@"aimAssist", m.aimAssist);
        readBool(@"visibleCheck", m.visibleCheck);
        readBool(@"ignoreKnocked", m.ignoreKnocked);
        readBool(@"targetBots", m.targetBots);
        readBool(@"fovCircle", m.fovCircle);
        readBool(@"aimLine", m.aimLine);
        readInt(@"targetBone", m.targetBone);
        readBool(@"espMaster", m.espMaster);
        readBool(@"espLines", m.espLines);
        readBool(@"espShowBox", m.espShowBox);
        readBool(@"espSkeleton", m.espSkeleton);
        readBool(@"espHealthBar", m.espHealthBar);
        readBool(@"espPlayerName", m.espPlayerName);
        readBool(@"espDistance", m.espDistance);
        readBool(@"espEdgeArrows", m.espEdgeArrows);
        readBool(@"espEnemyCount", m.espEnemyCount);
        readBool(@"espSpectatorCount", m.espSpectatorCount);
        readBool(@"showFlyIcon", m.showFlyIcon);
        readFloat(@"spectatorX", m.spectatorX);
        readFloat(@"spectatorY", m.spectatorY);
        readFloat(@"flyHudX", m.flyHudX);
        readFloat(@"flyHudY", m.flyHudY);
        readBool(@"espXRay", m.espXRay);
        readInt(@"espBoxStyle", m.espBoxStyle);
        readInt(@"espLineOrigin", m.espLineOrigin);
        readFloat(@"espLineHeight", m.espLineHeight);
        readBool(@"espHideBots", m.espHideBots);
        readFloat(@"espRange", m.espRange);
        readBool(@"screenCrosshair", m.screenCrosshair);
        readBool(@"hideInRecordings", m.hideInRecordings);
        readInt(@"hitEffectMode", m.hitEffectMode);
        return true;
    }
}

} // namespace ui

namespace {

constexpr float kScrollStartPx       = 8.f;
constexpr float kVerticalBias        = 1.2f;
constexpr float kFlingMinSpeed       = 10.f;
constexpr float kFlingMaxSpeed       = 4000.f;
constexpr float kFlingDecayPerSecond = 3.2f;
constexpr double kStaleVelocitySec   = 0.08;

std::string BundleFontPath(NSString* name) {
    NSString* p = [[NSBundle mainBundle] pathForResource:name ofType:@"ttf"];
    if (!p) p = [[NSBundle mainBundle] pathForResource:name ofType:@"ttf" inDirectory:@"Fonts"];
    return p != nil ? std::string(p.fileSystemRepresentation) : std::string();
}

static __weak MTKSurfaceCompositorView* gOverlayView = nil;
static id gBecomeActiveObs = nil;
static id gKeyWindowObs = nil;

static UIWindow* FindActiveKeyWindow(void) {
    UIApplication* app = [UIApplication sharedApplication];
    if (@available(iOS 13.0, *)) {
        UIWindow* fallback = nil;
        for (UIScene* scene in app.connectedScenes) {
            if (![scene isKindOfClass:[UIWindowScene class]]) continue;
            UIWindowScene* ws = (UIWindowScene*)scene;
            if (scene.activationState != UISceneActivationStateForegroundActive && fallback) continue;
            for (UIWindow* w in ws.windows) {
                if (w.isHidden) continue;
                if (w.isKeyWindow) return w;
                if (!fallback) fallback = w;
            }
        }
        if (fallback) return fallback;
    }
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
    return app.keyWindow ?: app.windows.firstObject;
#pragma clang diagnostic pop
}

static CaptureContainerView* FindCaptureContainer(UIView* view) {
    UIView* cur = view.superview;
    while (cur) {
        if ([cur isKindOfClass:[CaptureContainerView class]]) return (CaptureContainerView*)cur;
        cur = cur.superview;
    }
    return nil;
}

static void SetCaptureProtection(MTKSurfaceCompositorView* overlay, BOOL enabled) {
    if (!overlay) return;
    CaptureContainerView* existing = FindCaptureContainer(overlay);
    if (enabled && existing) {
        [existing attachContent:overlay];
        Poseidon::GetConfig().captureProtectionActive = existing.hasSecureContentCanvas;
        return;
    }
    if (!enabled && !existing) {
        Poseidon::GetConfig().captureProtectionActive = false;
        return;
    }

    UIWindow* hostWin = overlay.window ?: FindActiveKeyWindow();
    if (!hostWin) return;

    if (enabled) {
        [overlay removeFromSuperview];
        CaptureContainerView* container = [[CaptureContainerView alloc] initWithFrame:hostWin.bounds];
        container.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        [hostWin addSubview:container];
        [container attachContent:overlay];
        Poseidon::GetConfig().captureProtectionActive = container.hasSecureContentCanvas;
    } else {
        [overlay removeFromSuperview];
        [existing removeFromSuperview];
        overlay.frame = hostWin.bounds;
        [hostWin addSubview:overlay];
        Poseidon::GetConfig().captureProtectionActive = false;
    }
}

static void AttachOverlayToKeyWindow(void);

static void ToggleMenuWithDebounce(void) {
    static CFTimeInterval sLastToggle = 0;
    CFTimeInterval now = CACurrentMediaTime();
    if (now - sLastToggle < 0.35) return;
    sLastToggle = now;

    dispatch_async(dispatch_get_main_queue(), ^{
        gPoseidonModel.menuOpen = !gPoseidonModel.menuOpen;
        Poseidon::GetConfig().menuOpen = gPoseidonModel.menuOpen;
        if (!gPoseidonModel.menuOpen) {
            ui::SaveUiPreferences(gPoseidonModel);
        }
        AttachOverlayToKeyWindow();
    });
}

// Reliable 3-finger double-tap hook on UIWindow sendEvent: (never blocked by game views)
static IMP gOrigSendEvent = nullptr;
static void PoseidonSendEvent(id self, SEL _cmd, UIEvent* event) {
    if (gOrigSendEvent) {
        ((void (*)(id, SEL, UIEvent*))gOrigSendEvent)(self, _cmd, event);
    }
    if (!event || event.type != UIEventTypeTouches) return;

    static int sPeakTouches = 0;
    static CFTimeInterval sLastTapEnd = 0;
    static int sTapCount = 0;

    NSSet<UITouch*>* allTouches = [event allTouches];
    int activeTouches = 0;
    for (UITouch* t in allTouches) {
        if (t.phase == UITouchPhaseBegan || t.phase == UITouchPhaseMoved || t.phase == UITouchPhaseStationary) {
            ++activeTouches;
        }
    }

    CFTimeInterval now = CACurrentMediaTime();
    if (activeTouches > 0) {
        if (activeTouches > sPeakTouches) sPeakTouches = activeTouches;
    } else {
        if (sPeakTouches >= 3) {
            if (now - sLastTapEnd <= 0.45) {
                ++sTapCount;
            } else {
                sTapCount = 1;
            }
            sLastTapEnd = now;
            if (sTapCount >= 2) {
                sTapCount = 0;
                ToggleMenuWithDebounce();
            }
        }
        sPeakTouches = 0;
    }
}

static void InstallTouchHook(void) {
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        Method m = class_getInstanceMethod([UIWindow class], @selector(sendEvent:));
        if (m) {
            gOrigSendEvent = method_setImplementation(m, (IMP)PoseidonSendEvent);
        }
    });
}

} // namespace

@implementation MTKSurfaceCompositorView {
    BOOL _imguiReady;
    UITouch* _activeTouch;
    BOOL _draggingSpectator;
    CGRect _spectatorRect;
    CGPoint _spectatorDragOrigin;
    UILabel* _spectatorLabel;
    CGSize _spectatorLabelSize;
    int _displayedSpectatorCount;
    UIView* _flyHudView;
    UIView* _flyToggleBtn;
    UILabel* _flyToggleLabel;
    UIView* _flyToggleDot;
    UIView* _wallToggleBtn;
    UILabel* _wallToggleLabel;
    UIView* _wallToggleDot;
    UIView* _flyRockerView;
    UIView* _flyUpBtn;
    UIView* _flyDownBtn;
    UIView* _flyMidDot;
    CGRect _flyHudRect;
    CGRect _flyToggleRect;
    CGRect _wallToggleRect;
    CGRect _flyUpRect;
    CGRect _flyDownRect;
    BOOL _draggingFlyHud;
    BOOL _flyTouchOnToggle;
    BOOL _wallTouchOnToggle;
    BOOL _flyMovedSinceDown;
    CGPoint _flyHudDragOrigin;
    int _flyHoldDir; // -1=down, 0=hover, +1=up
    CGPoint _touchStart;
    CGPoint _touchLast;
    NSTimeInterval _touchLastTime;
    BOOL _scrolling;
    float _velocity;
    float _pendingScroll;
    BOOL _lowTier;
    BOOL _clearedIdle;
}

- (instancetype)initWithFrame:(CGRect)frame device:(id<MTLDevice>)device {
    self = [super initWithFrame:frame device:device];
    if (self) {
        self.delegate = self;
        self.colorPixelFormat = MTLPixelFormatBGRA8Unorm;
        self.clearColor = MTLClearColorMake(0.0, 0.0, 0.0, 0.0);
        self.backgroundColor = [UIColor clearColor];
        self.opaque = NO;
        self.layer.opaque = NO;
        self.framebufferOnly = YES;
        const NSInteger maxFps = std::clamp<NSInteger>(UIScreen.mainScreen.maximumFramesPerSecond, 60, 120);
        self.preferredFramesPerSecond = maxFps;
        self.multipleTouchEnabled = NO;
        self.commandQueue = [device newCommandQueue];

        _lowTier = NSProcessInfo.processInfo.physicalMemory < 3758096384ULL;
        const CGFloat nativeScale = std::max<CGFloat>(UIScreen.mainScreen.nativeScale, 1.0);
        self.contentScaleFactor = std::min<CGFloat>(nativeScale, _lowTier ? 1.5 : 2.0);

        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        io.ConfigFlags |= ImGuiConfigFlags_IsTouchScreen | ImGuiConfigFlags_NoMouseCursorChange;

        const std::string regular = BundleFontPath(@"JetBrainsMono-Regular");
        const std::string bold    = BundleFontPath(@"JetBrainsMono-Bold");
        ui::LoadFonts(io, (float)self.contentScaleFactor,
                      regular.empty() ? nullptr : regular.c_str(),
                      bold.empty() ? nullptr : bold.c_str());
        ui::ApplyStyle();
        ImGui_ImplMetal_Init(device);
        _imguiReady = YES;
    }
    return self;
}

- (BOOL)applyCaptureProtection:(BOOL)enabled {
    SetCaptureProtection(self, enabled);
    return YES;
}

- (void)resetInput {
    _activeTouch = nil;
    _draggingSpectator = NO;
    _draggingFlyHud = NO;
    _flyTouchOnToggle = NO;
    _wallTouchOnToggle = NO;
    _flyMovedSinceDown = NO;
    if (_flyHoldDir != 0) {
        [self setFlyHoldDirection:0];
    }
    _scrolling = NO;
    _velocity = 0.f;
    _pendingScroll = 0.f;
    if (!_imguiReady) return;
    ImGuiIO& io = ImGui::GetIO();
    io.AddMouseButtonEvent(0, false);
    io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
}

#pragma mark - Touch Passthrough & Smooth Scrolling

- (void)setFlyHoldDirection:(int)dir {
    _flyHoldDir = dir;
    const bool flyOn = gPoseidonModel.flyEnabled;
    const float v = (flyOn && dir > 0) ? 1.0f : ((flyOn && dir < 0) ? -1.0f : 0.0f);
    gPoseidonModel.flyVertical = v;
    Poseidon::GetConfig().flyEnabled = flyOn;
    Poseidon::GetConfig().flyVertical = v;

    UIColor* restBg = [UIColor colorWithWhite:1.0 alpha:0.04];
    UIColor* upActiveBg = [UIColor colorWithRed:0.686 green:0.376 blue:1.0 alpha:0.88];
    UIColor* dnActiveBg = [UIColor colorWithRed:0.48 green:0.56 blue:1.0 alpha:0.88];

    if (_flyUpBtn) {
        const BOOL upOn = (flyOn && dir > 0);
        _flyUpBtn.backgroundColor = upOn ? upActiveBg : restBg;
        _flyUpBtn.transform = upOn ? CGAffineTransformMakeScale(0.90, 0.90) : CGAffineTransformIdentity;
    }
    if (_flyDownBtn) {
        const BOOL downOn = (flyOn && dir < 0);
        _flyDownBtn.backgroundColor = downOn ? dnActiveBg : restBg;
        _flyDownBtn.transform = downOn ? CGAffineTransformMakeScale(0.90, 0.90) : CGAffineTransformIdentity;
    }
    if (_flyMidDot) {
        _flyMidDot.backgroundColor = (flyOn && dir > 0)
            ? [UIColor colorWithRed:0.75 green:0.46 blue:1.0 alpha:1.0]
            : ((flyOn && dir < 0)
                ? [UIColor colorWithRed:0.52 green:0.66 blue:1.0 alpha:1.0]
                : [UIColor colorWithWhite:1.0 alpha:0.28]);
    }
}

- (void)refreshFlyToggleAppearance {
    const BOOL on = gPoseidonModel.flyEnabled ? YES : NO;
    if (_flyToggleBtn) {
        _flyToggleBtn.backgroundColor = on
            ? [UIColor colorWithRed:0.15 green:0.09 blue:0.25 alpha:0.94]
            : [UIColor colorWithRed:0.06 green:0.065 blue:0.09 alpha:0.86];
        _flyToggleBtn.layer.borderColor = (on
            ? [UIColor colorWithRed:0.686 green:0.376 blue:1.0 alpha:0.95]
            : [UIColor colorWithWhite:1.0 alpha:0.18]).CGColor;
        _flyToggleBtn.layer.shadowColor = (on
            ? [UIColor colorWithRed:0.686 green:0.376 blue:1.0 alpha:1.0]
            : [UIColor blackColor]).CGColor;
        _flyToggleBtn.layer.shadowOpacity = on ? 0.68f : 0.35f;
    }
    if (_flyToggleLabel) {
        _flyToggleLabel.textColor = on
            ? [UIColor colorWithRed:0.86 green:0.72 blue:1.0 alpha:1.0]
            : [UIColor colorWithWhite:0.72 alpha:0.78];
    }
    if (_flyToggleDot) {
        _flyToggleDot.backgroundColor = on
            ? [UIColor colorWithRed:0.75 green:0.46 blue:1.0 alpha:1.0]
            : [UIColor colorWithWhite:0.55 alpha:0.45];
    }

    const BOOL wallOn = gPoseidonModel.wallWalkEnabled ? YES : NO;
    if (_wallToggleBtn) {
        _wallToggleBtn.backgroundColor = wallOn
            ? [UIColor colorWithRed:0.07 green:0.17 blue:0.24 alpha:0.94]
            : [UIColor colorWithRed:0.06 green:0.065 blue:0.09 alpha:0.86];
        _wallToggleBtn.layer.borderColor = (wallOn
            ? [UIColor colorWithRed:0.22 green:0.74 blue:0.97 alpha:0.95]
            : [UIColor colorWithWhite:1.0 alpha:0.18]).CGColor;
        _wallToggleBtn.layer.shadowColor = (wallOn
            ? [UIColor colorWithRed:0.22 green:0.74 blue:0.97 alpha:1.0]
            : [UIColor blackColor]).CGColor;
        _wallToggleBtn.layer.shadowOpacity = wallOn ? 0.68f : 0.35f;
    }
    if (_wallToggleLabel) {
        _wallToggleLabel.textColor = wallOn
            ? [UIColor colorWithRed:0.65 green:0.91 blue:1.0 alpha:1.0]
            : [UIColor colorWithWhite:0.72 alpha:0.78];
    }
    if (_wallToggleDot) {
        _wallToggleDot.backgroundColor = wallOn
            ? [UIColor colorWithRed:0.22 green:0.78 blue:1.0 alpha:1.0]
            : [UIColor colorWithWhite:0.55 alpha:0.45];
    }
}

- (BOOL)pointInFloatingBar:(CGPoint)point {
    if (!(gPoseidonModel.showFlyIcon || gPoseidonModel.flyEnabled || gPoseidonModel.wallWalkEnabled)) {
        return NO;
    }
    if (!CGRectIsNull(_flyToggleRect) && CGRectContainsPoint(_flyToggleRect, point)) return YES;
    if (!CGRectIsNull(_wallToggleRect) && CGRectContainsPoint(_wallToggleRect, point)) return YES;
    if (gPoseidonModel.flyEnabled) {
        if (!CGRectIsNull(_flyUpRect) && CGRectContainsPoint(_flyUpRect, point)) return YES;
        if (!CGRectIsNull(_flyDownRect) && CGRectContainsPoint(_flyDownRect, point)) return YES;
    }
    return NO;
}

- (UIView*)hitTest:(CGPoint)point withEvent:(UIEvent*)event {
    const bool onCounter = gPoseidonModel.espSpectatorCount && CGRectContainsPoint(_spectatorRect, point);
    const bool onBar = [self pointInFloatingBar:point];
    return (gPoseidonModel.menuOpen || onCounter || onBar) ? self : nil;
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    if (!_imguiReady || _activeTouch) return;
    UITouch* t = touches.anyObject;
    if (!t) return;
    CGPoint point = [t locationInView:self];
    if ([self pointInFloatingBar:point]) {
        _activeTouch = t;
        _touchStart = point;
        _touchLast = point;
        _touchLastTime = t.timestamp;
        _flyMovedSinceDown = NO;
        _flyTouchOnToggle = !CGRectIsNull(_flyToggleRect) && CGRectContainsPoint(_flyToggleRect, point);
        _wallTouchOnToggle = !CGRectIsNull(_wallToggleRect) && CGRectContainsPoint(_wallToggleRect, point);
        if (_flyTouchOnToggle || _wallTouchOnToggle) {
            _draggingFlyHud = YES;
            _flyHudDragOrigin = _flyHudRect.origin;
        } else if (gPoseidonModel.flyEnabled && CGRectContainsPoint(_flyUpRect, point)) {
            _draggingFlyHud = NO;
            [self setFlyHoldDirection:1];
        } else if (gPoseidonModel.flyEnabled && CGRectContainsPoint(_flyDownRect, point)) {
            _draggingFlyHud = NO;
            [self setFlyHoldDirection:-1];
        } else {
            _draggingFlyHud = YES;
            _flyHudDragOrigin = _flyHudRect.origin;
        }
        return;
    }
    _draggingSpectator = gPoseidonModel.espSpectatorCount && CGRectContainsPoint(_spectatorRect, point);
    if (!_draggingSpectator && !gPoseidonModel.menuOpen) return;
    _activeTouch = t;
    _touchStart = point;
    _touchLast = _touchStart;
    _touchLastTime = t.timestamp;
    _scrolling = NO;
    _velocity = 0.f;

    if (_draggingSpectator) {
        _spectatorDragOrigin = _spectatorRect.origin;
        return;
    }

    ImGuiIO& io = ImGui::GetIO();
    io.AddMousePosEvent((float)_touchStart.x, (float)_touchStart.y);
    io.AddMouseButtonEvent(0, true);
}

- (void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    if (!_imguiReady || !_activeTouch || ![touches containsObject:_activeTouch]) return;
    CGPoint pt = [_activeTouch locationInView:self];
    const float dx = (float)(pt.x - _touchStart.x);
    const float dy = (float)(pt.y - _touchStart.y);
    if (_draggingFlyHud) {
        if (dx * dx + dy * dy >= 36.f) {
            _flyMovedSinceDown = YES;
        }
        if (_flyMovedSinceDown) {
            gPoseidonModel.flyHudX = (float)(_flyHudDragOrigin.x + dx);
            gPoseidonModel.flyHudY = (float)(_flyHudDragOrigin.y + dy);
        }
        return;
    }
    if (_flyHoldDir != 0) {
        if (CGRectContainsPoint(_flyUpRect, pt)) {
            if (_flyHoldDir != 1) [self setFlyHoldDirection:1];
        } else if (CGRectContainsPoint(_flyDownRect, pt)) {
            if (_flyHoldDir != -1) [self setFlyHoldDirection:-1];
        }
        return;
    }
    if (_draggingSpectator) {
        gPoseidonModel.spectatorX = (float)(_spectatorDragOrigin.x + dx);
        gPoseidonModel.spectatorY = (float)(_spectatorDragOrigin.y + dy);
        return;
    }
    const float stepY = (float)(pt.y - _touchLast.y);
    const double dt = _activeTouch.timestamp - _touchLastTime;

    if (!_scrolling && !ui::Frame().out.lockScroll &&
        std::fabs(dy) >= kScrollStartPx && std::fabs(dy) > std::fabs(dx) * kVerticalBias) {
        _scrolling = YES;
        ImGuiIO& io = ImGui::GetIO();
        io.AddMouseButtonEvent(0, false);
        io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
    }

    if (_scrolling) {
        _pendingScroll += stepY;
        if (dt > 0.0005) {
            float v = (float)(stepY / dt);
            _velocity = std::clamp(v, -kFlingMaxSpeed, kFlingMaxSpeed);
        }
    } else {
        ImGui::GetIO().AddMousePosEvent((float)pt.x, (float)pt.y);
    }

    _touchLast = pt;
    _touchLastTime = _activeTouch.timestamp;
}

- (void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    if (!_imguiReady || !_activeTouch || ![touches containsObject:_activeTouch]) return;
    if (_draggingFlyHud || _flyHoldDir != 0 || _flyTouchOnToggle || _wallTouchOnToggle) {
        const BOOL wasTapOnFly = _flyTouchOnToggle && !_flyMovedSinceDown;
        const BOOL wasTapOnWall = _wallTouchOnToggle && !_flyMovedSinceDown;
        const BOOL wasDragging = _draggingFlyHud && _flyMovedSinceDown;
        _activeTouch = nil;
        _draggingFlyHud = NO;
        _flyTouchOnToggle = NO;
        _wallTouchOnToggle = NO;
        _flyMovedSinceDown = NO;
        if (wasTapOnFly) {
            gPoseidonModel.flyEnabled = !gPoseidonModel.flyEnabled;
            [self setFlyHoldDirection:0];
            [self refreshFlyToggleAppearance];
            ui::SyncConfig(gPoseidonModel);
        } else if (wasTapOnWall) {
            gPoseidonModel.wallWalkEnabled = !gPoseidonModel.wallWalkEnabled;
            [self refreshFlyToggleAppearance];
            ui::SyncConfig(gPoseidonModel);
        } else {
            [self setFlyHoldDirection:0];
            if (wasDragging) ui::SaveUiPreferences(gPoseidonModel);
        }
        return;
    }
    if (_draggingSpectator) {
        _activeTouch = nil;
        _draggingSpectator = NO;
        return;
    }
    if (_scrolling) {
        if (_activeTouch.timestamp - _touchLastTime > kStaleVelocitySec) _velocity = 0.f;
    } else {
        CGPoint pt = [_activeTouch locationInView:self];
        ImGuiIO& io = ImGui::GetIO();
        io.AddMousePosEvent((float)pt.x, (float)pt.y);
        io.AddMouseButtonEvent(0, false);
    }
    _activeTouch = nil;
    _scrolling = NO;
}

- (void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event {
    [self resetInput];
}

#pragma mark - MTKViewDelegate

- (void)updateSpectatorCounter:(BOOL)visible count:(int)count {
    if (!visible) {
        if (_spectatorLabel && !_spectatorLabel.hidden) _spectatorLabel.hidden = YES;
        _spectatorRect = CGRectNull;
        return;
    }
    if (!_spectatorLabel) {
        _spectatorLabel = [[UILabel alloc] initWithFrame:CGRectZero];
        _spectatorLabel.userInteractionEnabled = NO;
        _spectatorLabel.textAlignment = NSTextAlignmentCenter;
        _spectatorLabel.backgroundColor = [UIColor colorWithRed:0.086 green:0.102 blue:0.125 alpha:0.86];
        _spectatorLabel.clipsToBounds = YES;
        [self addSubview:_spectatorLabel];
        _displayedSpectatorCount = -1;
    }
    if (count != _displayedSpectatorCount) {
        _displayedSpectatorCount = count;
        UIFont* font = [UIFont monospacedDigitSystemFontOfSize:13.5f weight:UIFontWeightMedium];
        UIColor* numColor = count > 0 ? [UIColor colorWithRed:0.93 green:0.78 blue:0.25 alpha:1.f]
                                      : [UIColor colorWithWhite:0.92 alpha:1.f];
        UIColor* labelColor = [UIColor colorWithRed:0.92 green:0.93 blue:0.95 alpha:1.f];

        NSMutableAttributedString* attr = [[NSMutableAttributedString alloc] init];
        if (@available(iOS 13.0, *)) {
            UIImageSymbolConfiguration* cfg = [UIImageSymbolConfiguration configurationWithPointSize:13.f weight:UIImageSymbolWeightMedium];
            UIImage* eye = [[UIImage systemImageNamed:@"eye.fill" withConfiguration:cfg]
                imageWithTintColor:[UIColor whiteColor] renderingMode:UIImageRenderingModeAlwaysOriginal];
            if (eye) {
                NSTextAttachment* att = [[NSTextAttachment alloc] init];
                att.image = eye;
                const CGFloat yOff = (font.capHeight - eye.size.height) * 0.5f;
                att.bounds = CGRectMake(0.f, yOff, eye.size.width, eye.size.height);
                [attr appendAttributedString:[NSAttributedString attributedStringWithAttachment:att]];
                [attr appendAttributedString:[[NSAttributedString alloc] initWithString:@"  " attributes:@{NSFontAttributeName: font}]];
            }
        }
        NSString* numStr = [NSString stringWithFormat:@"%d ", count];
        [attr appendAttributedString:[[NSAttributedString alloc] initWithString:numStr
            attributes:@{NSFontAttributeName: font, NSForegroundColorAttributeName: numColor}]];
        NSString* word = (count == 1) ? @"Spectator" : @"Spectators";
        [attr appendAttributedString:[[NSAttributedString alloc] initWithString:word
            attributes:@{NSFontAttributeName: font, NSForegroundColorAttributeName: labelColor}]];

        _spectatorLabel.attributedText = attr;
        const CGSize text = [_spectatorLabel sizeThatFits:CGSizeMake(CGFLOAT_MAX, CGFLOAT_MAX)];
        const CGFloat pillH = std::max<CGFloat>(30.f, text.height + 10.f);
        _spectatorLabelSize = CGSizeMake(text.width + 26.f, pillH);
        _spectatorLabel.layer.cornerRadius = pillH * 0.5f;
    }

    auto& model = gPoseidonModel;
    const UIEdgeInsets sa = self.safeAreaInsets;
    const CGFloat w = self.bounds.size.width;
    const CGFloat h = self.bounds.size.height;
    const CGFloat cardW = _spectatorLabelSize.width;
    const CGFloat cardH = _spectatorLabelSize.height;
    const CGFloat maxX = std::max(sa.left, w - sa.right - cardW);
    const CGFloat maxY = std::max(sa.top, h - sa.bottom - cardH);
    const CGFloat x = (std::isfinite(model.spectatorX) && (model.spectatorX != -1.f || _draggingSpectator))
        ? model.spectatorX : (w - cardW) * 0.5f;
    const CGFloat y = (std::isfinite(model.spectatorY) && (model.spectatorY != -1.f || _draggingSpectator))
        ? model.spectatorY : sa.top + 48.f;
    model.spectatorX = (float)std::clamp(x, sa.left, maxX);
    model.spectatorY = (float)std::clamp(y, sa.top, maxY);
    _spectatorRect = CGRectMake(model.spectatorX, model.spectatorY, cardW, cardH);
    if (!CGRectEqualToRect(_spectatorLabel.frame, _spectatorRect)) _spectatorLabel.frame = _spectatorRect;
    if (_spectatorLabel.hidden) _spectatorLabel.hidden = NO;
}

- (void)updateFlyHud:(BOOL)visible {
    if (!visible) {
        if (_flyHudView && !_flyHudView.hidden) _flyHudView.hidden = YES;
        _flyHudRect = CGRectNull;
        _flyToggleRect = CGRectNull;
        _wallToggleRect = CGRectNull;
        _flyUpRect = CGRectNull;
        _flyDownRect = CGRectNull;
        if (_flyHoldDir != 0 || gPoseidonModel.flyVertical != 0.0f) {
            [self setFlyHoldDirection:0];
        }
        return;
    }

    const CGFloat orbD = 46.f;
    const CGFloat rockerW = 44.f;
    const CGFloat rockerH = 104.f;
    const CGFloat gap = 8.f;
    const BOOL showArrows = gPoseidonModel.flyEnabled ? YES : NO;
    const CGFloat hudW = orbD * 2.f + gap;
    const CGFloat hudH = showArrows ? (orbD + gap + rockerH) : orbD;
    const CGFloat wallX = orbD + gap;
    const CGFloat rockerX = (orbD - rockerW) * 0.5f;
    const CGFloat rockerY = orbD + gap;

    if (!_flyHudView) {
        _flyHudView = [[UIView alloc] initWithFrame:CGRectMake(0, 0, hudW, orbD + gap + rockerH)];
        _flyHudView.userInteractionEnabled = NO;
        _flyHudView.backgroundColor = [UIColor clearColor];

        // Top-left circular 0xposeidon FLY orb (tap to toggle Fly ON/OFF, drag to reposition)
        _flyToggleBtn = [[UIView alloc] initWithFrame:CGRectMake(0.f, 0.f, orbD, orbD)];
        _flyToggleBtn.userInteractionEnabled = NO;
        _flyToggleBtn.layer.cornerRadius = orbD * 0.5f;
        _flyToggleBtn.layer.borderWidth = 1.5f;
        _flyToggleBtn.layer.shadowRadius = 9.f;
        _flyToggleBtn.layer.shadowOffset = CGSizeMake(0, 2);

        _flyToggleDot = [[UIView alloc] initWithFrame:CGRectMake((orbD - 5.f) * 0.5f, 8.f, 5.f, 5.f)];
        _flyToggleDot.layer.cornerRadius = 2.5f;
        [_flyToggleBtn addSubview:_flyToggleDot];

        _flyToggleLabel = [[UILabel alloc] initWithFrame:CGRectMake(0.f, 16.f, orbD, 20.f)];
        _flyToggleLabel.text = @"FLY";
        _flyToggleLabel.textAlignment = NSTextAlignmentCenter;
        _flyToggleLabel.font = [UIFont monospacedSystemFontOfSize:11.f weight:UIFontWeightBold];
        [_flyToggleBtn addSubview:_flyToggleLabel];
        [_flyHudView addSubview:_flyToggleBtn];

        // Top-right circular 0xposeidon WALL orb (tap to toggle Wall Hack ON/OFF, drag to reposition)
        _wallToggleBtn = [[UIView alloc] initWithFrame:CGRectMake(wallX, 0.f, orbD, orbD)];
        _wallToggleBtn.userInteractionEnabled = NO;
        _wallToggleBtn.layer.cornerRadius = orbD * 0.5f;
        _wallToggleBtn.layer.borderWidth = 1.5f;
        _wallToggleBtn.layer.shadowRadius = 9.f;
        _wallToggleBtn.layer.shadowOffset = CGSizeMake(0, 2);

        _wallToggleDot = [[UIView alloc] initWithFrame:CGRectMake((orbD - 5.f) * 0.5f, 8.f, 5.f, 5.f)];
        _wallToggleDot.layer.cornerRadius = 2.5f;
        [_wallToggleBtn addSubview:_wallToggleDot];

        _wallToggleLabel = [[UILabel alloc] initWithFrame:CGRectMake(0.f, 16.f, orbD, 20.f)];
        _wallToggleLabel.text = @"WALL";
        _wallToggleLabel.textAlignment = NSTextAlignmentCenter;
        _wallToggleLabel.font = [UIFont monospacedSystemFontOfSize:10.f weight:UIFontWeightBold];
        [_wallToggleBtn addSubview:_wallToggleLabel];
        [_flyHudView addSubview:_wallToggleBtn];

        // Bespoke vertical obsidian-glass altitude rocker capsule
        _flyRockerView = [[UIView alloc] initWithFrame:CGRectMake(rockerX, rockerY, rockerW, rockerH)];
        _flyRockerView.userInteractionEnabled = NO;
        _flyRockerView.backgroundColor = [UIColor colorWithRed:0.055 green:0.059 blue:0.086 alpha:0.88];
        _flyRockerView.layer.cornerRadius = rockerW * 0.5f;
        _flyRockerView.layer.borderWidth = 1.1f;
        _flyRockerView.layer.borderColor = [UIColor colorWithRed:0.686 green:0.376 blue:1.0 alpha:0.36].CGColor;
        _flyRockerView.layer.shadowColor = [UIColor blackColor].CGColor;
        _flyRockerView.layer.shadowOpacity = 0.45f;
        _flyRockerView.layer.shadowRadius = 8.f;
        _flyRockerView.layer.shadowOffset = CGSizeMake(0, 3);

        auto makeArrowPad = ^(CGRect frame, NSString* symbolName, NSString* fallbackText) {
            UIView* pad = [[UIView alloc] initWithFrame:frame];
            pad.userInteractionEnabled = NO;
            pad.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.04];
            pad.layer.cornerRadius = frame.size.width * 0.5f;
            BOOL added = NO;
            if (@available(iOS 13.0, *)) {
                UIImageSymbolConfiguration* symCfg =
                    [UIImageSymbolConfiguration configurationWithPointSize:16.f weight:UIImageSymbolWeightSemibold];
                UIImage* img = [[UIImage systemImageNamed:symbolName withConfiguration:symCfg]
                    imageWithTintColor:[UIColor whiteColor] renderingMode:UIImageRenderingModeAlwaysOriginal];
                if (img) {
                    UIImageView* iv = [[UIImageView alloc] initWithImage:img];
                    iv.contentMode = UIViewContentModeCenter;
                    iv.frame = pad.bounds;
                    [pad addSubview:iv];
                    added = YES;
                }
            }
            if (!added) {
                UILabel* lbl = [[UILabel alloc] initWithFrame:pad.bounds];
                lbl.text = fallbackText;
                lbl.textAlignment = NSTextAlignmentCenter;
                lbl.font = [UIFont systemFontOfSize:16.f weight:UIFontWeightBold];
                lbl.textColor = [UIColor whiteColor];
                [pad addSubview:lbl];
            }
            return pad;
        };

        const CGFloat padD = 36.f;
        const CGFloat padX = (rockerW - padD) * 0.5f;
        _flyUpBtn = makeArrowPad(CGRectMake(padX, 5.f, padD, padD), @"arrow.up", @"↑");
        [_flyRockerView addSubview:_flyUpBtn];

        UIView* sep = [[UIView alloc] initWithFrame:CGRectMake((rockerW - 18.f) * 0.5f, rockerH * 0.5f - 0.5f, 18.f, 1.f)];
        sep.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.14];
        [_flyRockerView addSubview:sep];

        _flyMidDot = [[UIView alloc] initWithFrame:CGRectMake((rockerW - 4.f) * 0.5f, rockerH * 0.5f - 2.f, 4.f, 4.f)];
        _flyMidDot.layer.cornerRadius = 2.f;
        _flyMidDot.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.28];
        [_flyRockerView addSubview:_flyMidDot];

        _flyDownBtn = makeArrowPad(CGRectMake(padX, rockerH - padD - 5.f, padD, padD), @"arrow.down", @"↓");
        [_flyRockerView addSubview:_flyDownBtn];

        [_flyHudView addSubview:_flyRockerView];
        [self addSubview:_flyHudView];
    }

    [self refreshFlyToggleAppearance];
    if (_flyRockerView) _flyRockerView.hidden = !showArrows;

    auto& model = gPoseidonModel;
    const UIEdgeInsets sa = self.safeAreaInsets;
    const CGFloat w = self.bounds.size.width;
    const CGFloat h = self.bounds.size.height;
    const CGFloat maxX = std::max(sa.left, w - sa.right - hudW);
    const CGFloat maxY = std::max(sa.top, h - sa.bottom - hudH);
    const CGFloat x = (std::isfinite(model.flyHudX) && (model.flyHudX != -1.f || _draggingFlyHud))
        ? model.flyHudX : (w - sa.right - hudW - 16.f);
    const CGFloat y = (std::isfinite(model.flyHudY) && (model.flyHudY != -1.f || _draggingFlyHud))
        ? model.flyHudY : (h - (orbD + gap + rockerH)) * 0.5f;
    model.flyHudX = (float)std::clamp(x, sa.left, maxX);
    model.flyHudY = (float)std::clamp(y, sa.top, maxY);
    _flyHudRect = CGRectMake(model.flyHudX, model.flyHudY, hudW, hudH);
    _flyToggleRect = CGRectMake(model.flyHudX, model.flyHudY, orbD, orbD);
    _wallToggleRect = CGRectMake(model.flyHudX + wallX, model.flyHudY, orbD, orbD);
    _flyUpRect = showArrows ? CGRectMake(model.flyHudX - 4.f, model.flyHudY + rockerY - 2.f, orbD + 8.f, rockerH * 0.5f + 2.f) : CGRectNull;
    _flyDownRect = showArrows ? CGRectMake(model.flyHudX - 4.f, model.flyHudY + rockerY + rockerH * 0.5f, orbD + 8.f, rockerH * 0.5f + 2.f) : CGRectNull;
    if (!CGRectEqualToRect(_flyHudView.frame, _flyHudRect)) _flyHudView.frame = _flyHudRect;
    if (_flyHudView.hidden) _flyHudView.hidden = NO;
}

- (void)mtkView:(MTKView*)view drawableSizeWillChange:(CGSize)size {}

- (void)drawInMTKView:(MTKView*)view {
    @autoreleasepool {
        if ([UIApplication sharedApplication].applicationState != UIApplicationStateActive) return;

        auto& cfg = Poseidon::GetConfig();
        CFTimeInterval now = CACurrentMediaTime();
        static CFTimeInterval sLastCapCheck = 0.0;
        if (now - sLastCapCheck >= 0.25) {
            sLastCapCheck = now;
            if (@available(iOS 11.0, *)) {
                cfg.screenRecordingActive = (UIScreen.mainScreen.isCaptured == YES);
            } else {
                cfg.screenRecordingActive = false;
            }
        }
        // Check the actual hierarchy every frame; a detached secure canvas must
        // not leave a body highlight drawing into a plain view until the poll.
        CaptureContainerView* captureContainer = FindCaptureContainer(self);
        const bool wrappedNow = (captureContainer != nil);
        cfg.captureProtectionActive = captureContainer.hasSecureContentCanvas;
        if (cfg.settingsHideInRecordings != wrappedNow ||
            (cfg.settingsHideInRecordings && !cfg.captureProtectionActive)) {
            SetCaptureProtection(self, cfg.settingsHideInRecordings ? YES : NO);
        }

        if (view.bounds.size.width <= 0 || view.bounds.size.height <= 0) return;

        const float w  = (float)view.bounds.size.width;
        const float h  = (float)view.bounds.size.height;
        const float gameScale = (float)std::max<CGFloat>(UIScreen.mainScreen.nativeScale, 1.0);
        static float sLastW = 0.f, sLastH = 0.f, sLastScale = 0.f;
        if (w != sLastW || h != sLastH || gameScale != sLastScale) {
            sLastW = w;
            sLastH = h;
            sLastScale = gameScale;
            Poseidon::PythonBridge::Instance().UpdateScreenMetrics(w, h, gameScale, gameScale);
        }

        const bool authorized = KeyAuth::IsAuthorized();
        static bool sSawBootBusy = false;
        static bool sBootPrompted = false;
        if (KeyAuth::IsBusy()) {
            sSawBootBusy = true;
        } else if (sSawBootBusy && !sBootPrompted) {
            sBootPrompted = true;
            if (!authorized) {
                gPoseidonModel.menuOpen = true;
                cfg.menuOpen = true;
            }
        }

        static const Poseidon::EspSnapshot kEmptySnap{};
        auto snapPtr = authorized ? Poseidon::PythonBridge::Instance().GetLatestSnapshot() : nullptr;
        auto lootPtr = authorized && cfg.lootEsp ? Poseidon::PythonBridge::Instance().GetLatestLoot() : nullptr;
        const bool hasSnap = (snapPtr != nullptr);
        const bool hasLoot = lootPtr && !lootPtr->items.empty() && !cfg.selectedLootPropIds.empty();
        const bool hasDrawableEsp = hasSnap && (cfg.espMaster || cfg.aimShowLine) && !snapPtr->entities.empty();
        const bool wantFov = cfg.aimShowFovCircle && (cfg.aimMaster || cfg.aimSilent || cfg.aimSilent360 || cfg.aimSilent360Target);
        const int specCount = hasSnap ? snapPtr->spectatorCount : 0;
        const bool wantCounter = authorized && gPoseidonModel.espSpectatorCount &&
                                 (specCount > 0 || gPoseidonModel.menuOpen);
        [self updateSpectatorCounter:wantCounter count:specCount];
        const bool wantFlyHud = authorized && (gPoseidonModel.showFlyIcon || gPoseidonModel.flyEnabled || gPoseidonModel.wallWalkEnabled);
        [self updateFlyHud:wantFlyHud];
        const bool wantOverlayDraw = gPoseidonModel.menuOpen || (authorized && (hasDrawableEsp || hasLoot || wantFov));
        if (!wantOverlayDraw && _clearedIdle) {
            return;
        }
        if (wantOverlayDraw) _clearedIdle = NO;

        ImGuiIO& io = ImGui::GetIO();
        const float sx = (float)(view.drawableSize.width  / view.bounds.size.width);
        const float sy = (float)(view.drawableSize.height / view.bounds.size.height);
        io.DisplaySize = ImVec2(w, h);
        io.DisplayFramebufferScale = ImVec2(sx, sy);

        float dt = (self.lastFrame > 0.0) ? (float)std::clamp(now - self.lastFrame, 0.001, 0.1) : (1.0f / 60.0f);
        io.DeltaTime = dt;
        self.lastFrame = now;

        float scrollDelta = _pendingScroll;
        _pendingScroll = 0.f;
        if (!_activeTouch && std::fabs(_velocity) >= kFlingMinSpeed) {
            scrollDelta += _velocity * dt;
            _velocity *= std::exp(-kFlingDecayPerSecond * dt);
            if ((scrollDelta > 0.f && ui::Frame().out.atTop) ||
                (scrollDelta < 0.f && ui::Frame().out.atBottom)) {
                _velocity = 0.f;
            }
        } else if (!_activeTouch) {
            _velocity = 0.f;
        }

        UIEdgeInsets sa = view.safeAreaInsets;
        ui::FrameInput& fin = ui::Frame().in;
        fin.safeArea     = {(float)sa.top, (float)sa.left, (float)sa.bottom, (float)sa.right};
        fin.scrollDeltaY = scrollDelta;
        fin.lowQuality   = _lowTier;

        MTLRenderPassDescriptor* rpd = view.currentRenderPassDescriptor;
        id<CAMetalDrawable> drawable = view.currentDrawable;
        if (!rpd || !drawable) return;

        rpd.colorAttachments[0].loadAction  = MTLLoadActionClear;
        rpd.colorAttachments[0].storeAction = MTLStoreActionStore;
        rpd.colorAttachments[0].clearColor  = MTLClearColorMake(0.0, 0.0, 0.0, 0.0);

        id<MTLCommandBuffer> cmdBuf = [self.commandQueue commandBuffer];
        id<MTLRenderCommandEncoder> enc = [cmdBuf renderCommandEncoderWithDescriptor:rpd];
        if (!cmdBuf || !enc) return;

        if (!wantOverlayDraw) {
            [enc endEncoding];
            [cmdBuf presentDrawable:drawable];
            [cmdBuf commit];
            _clearedIdle = YES;
            return;
        }

        [CATransaction begin];
        [CATransaction setDisableActions:YES];

        ImGui_ImplMetal_NewFrame(rpd);
        ImGui::NewFrame();

        // 1. Render ESP / Crosshair / FOV Circle only when authorized
        if (authorized && (hasSnap || cfg.settingsCrosshair || cfg.aimShowFovCircle)) {
            Poseidon::RenderESPOverlay(w, h, ImGui::GetBackgroundDrawList(),
                                       hasSnap ? *snapPtr : kEmptySnap, cfg);
        }
        if (hasLoot) {
            Poseidon::RenderLootOverlay(ImGui::GetBackgroundDrawList(), *lootPtr, cfg);
        }

        // 2. Render Poseidon UI (shows KeyAuth gate until authorized)
        if (gPoseidonModel.menuOpen) {
            ui::Draw(gPoseidonModel, gPoseidonLog);
            if (gPoseidonModel.resetRequested) {
                gPoseidonModel = ui::UiModel{};
                gPoseidonModel.menuOpen = true;
                ui::SyncConfig(gPoseidonModel);
                ui::SaveUiPreferences(gPoseidonModel);
            }
        }

        ImGui::Render();
        ImGui_ImplMetal_RenderDrawData(ImGui::GetDrawData(), cmdBuf, enc);

        [CATransaction commit];
        [enc endEncoding];
        [cmdBuf presentDrawable:drawable];
        [cmdBuf commit];
    }
}

@end

namespace {

static void AttachOverlayToKeyWindow(void) {
    UIWindow* keyWin = FindActiveKeyWindow();
    if (!keyWin) {
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(0.5 * NSEC_PER_SEC)),
                       dispatch_get_main_queue(), ^{ AttachOverlayToKeyWindow(); });
        return;
    }

    MTKSurfaceCompositorView* overlay = gOverlayView;
    if (!overlay) {
        id<MTLDevice> dev = MTLCreateSystemDefaultDevice();
        if (!dev) return;
        overlay = [[MTKSurfaceCompositorView alloc] initWithFrame:keyWin.bounds device:dev];
        overlay.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        gOverlayView = overlay;
    }

    CaptureContainerView* cap = FindCaptureContainer(overlay);
    if (cap) {
        if (cap.superview != keyWin) {
            [cap removeFromSuperview];
            cap.frame = keyWin.bounds;
            [keyWin addSubview:cap];
        }
        [keyWin bringSubviewToFront:cap];
    } else {
        if (overlay.superview != keyWin) {
            [overlay removeFromSuperview];
            overlay.frame = keyWin.bounds;
            [keyWin addSubview:overlay];
        }
        [keyWin bringSubviewToFront:overlay];
    }
}

} // namespace

__attribute__((constructor))
static void PoseidonEntry(void) {
    @autoreleasepool {
        DeviceIdSpoofer::install();
        AntiCheatBypass::InstallRuntimeHooks();
        InstallTouchHook();

        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1.0 * NSEC_PER_SEC)),
                       dispatch_get_main_queue(), ^{
            ui::LoadUiPreferences(gPoseidonModel);
            ui::SyncConfig(gPoseidonModel);
            KeyAuth::Init();
            if (!KeyAuth::HasSavedKey()) {
                gPoseidonModel.menuOpen = true;
                Poseidon::GetConfig().menuOpen = true;
            }
            AttachOverlayToKeyWindow();
            Poseidon::PythonBridge::Instance().Start();

            if (!gBecomeActiveObs) {
                gBecomeActiveObs = [[NSNotificationCenter defaultCenter]
                    addObserverForName:UIApplicationDidBecomeActiveNotification
                                object:nil
                                 queue:[NSOperationQueue mainQueue]
                            usingBlock:^(NSNotification* note) {
                                (void)note;
                                AttachOverlayToKeyWindow();
                            }];
            }
            if (!gKeyWindowObs) {
                gKeyWindowObs = [[NSNotificationCenter defaultCenter]
                    addObserverForName:UIWindowDidBecomeKeyNotification
                                object:nil
                                 queue:[NSOperationQueue mainQueue]
                            usingBlock:^(NSNotification* note) {
                                (void)note;
                                AttachOverlayToKeyWindow();
                            }];
            }
        });
    }
}
