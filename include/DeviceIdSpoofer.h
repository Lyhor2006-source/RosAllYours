// Objective-C++/C++, ROS Hariki iOS v151, iOS arm64.
#pragma once

#ifdef __OBJC__
@class NSString;
#endif

namespace DeviceIdSpoofer {

bool install();
bool enabled_for_next_launch();
void set_enabled_for_next_launch(bool enabled);
bool active();
void rotate_for_next_launch();
void clear_hariki_session();
const char* detected_idfv();
const char* active_uuid_cstr();
const char* keychain_hwid_cstr();
bool activate_now();
const char* status_message();

#ifdef __OBJC__
NSString* ActiveUuidNSString();
#endif

} // namespace DeviceIdSpoofer
