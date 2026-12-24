#pragma once

#include <cstdint>

namespace StealthHooks {

// Installs comprehensive anti-detection hooks to hide dylibs from:
// - dyld enumeration (_dyld_image_count, _dyld_get_image_name, etc.)
// - File system checks (stat, access, opendir, readdir)
// - Dynamic linking queries (dlopen, dladdr, dlsym)
// - Stack traces and bundle enumeration
void InstallStealthHooks();

// Returns true if stealth hooks are active
bool IsActive();

// Returns the number of hidden dylib images
uint32_t GetHiddenImageCount();

} // namespace StealthHooks
