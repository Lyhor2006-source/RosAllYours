#pragma once

#include <cstddef>

namespace MemoryProtection {

// Installs hooks to hide our dylib memory regions from anti-cheat scans
// Hooks: vm_region, task_info, and other memory introspection APIs
void InstallMemoryProtection();

// Returns the number of protected memory regions
size_t GetProtectedRegionCount();

} // namespace MemoryProtection
