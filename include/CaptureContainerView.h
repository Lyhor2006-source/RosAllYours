#pragma once

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

// Non-focusable UITextField subclass used to host iOS's secure text canvas.
// Capture exclusion for this custom view hierarchy must be verified on device.
@interface CaptureTextField : UITextField
@end

@interface CaptureContainerView : UIView

@property (nonatomic, strong) CaptureTextField* secureField;
@property (nonatomic, weak, nullable) UIView* secureCanvas;
@property (nonatomic, strong, nullable) UIView* contentView;
// Reports attachment to the secure canvas, not verified capture exclusion.
@property (nonatomic, readonly) BOOL hasSecureContentCanvas;

- (void)attachContent:(UIView*)content;

@end

NS_ASSUME_NONNULL_END
