#pragma once

#import <MetalKit/MetalKit.h>
#import <UIKit/UIKit.h>

@interface MTKSurfaceCompositorView : MTKView <MTKViewDelegate>

@property (nonatomic, strong) id<MTLCommandQueue> commandQueue;
@property (nonatomic, strong) UIVisualEffectView* menuBlur;
@property (nonatomic, assign) CFTimeInterval lastFrame;

- (BOOL)applyCaptureProtection:(BOOL)enabled;
- (void)resetInput;

@end
