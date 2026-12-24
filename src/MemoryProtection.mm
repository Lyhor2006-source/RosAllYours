// Memory protection to hide modifications from anti-cheat memory scanning
#import <Foundation/Foundation.h>
#include "fishhook.h"
#ifndef POSEIDON_DEBUG_LOGS
#define NSLog(...) ((void)0)
#endif
#include <dlfcn.h>
#include <mach/mach.h>
#include <mach/vm_map.h>
#include <mach-o/dyld.h>
#include <mach-o/loader.h>
#include <vector>
#include <string>
#include <algorithm>

namespace MemoryProtection {

namespace {

struct ProtectedRegion {
    vm_address_t start;
    vm_size_t size;
    std::string name;
};

static std::vector<ProtectedRegion> gProtectedRegions;

// Hook vm_region to hide our memory regions
static kern_return_t (*original_vm_region)(
    vm_map_t target_task,
    vm_address_t *address,
    vm_size_t *size,
    vm_region_flavor_t flavor,
    vm_region_info_t info,
    mach_msg_type_number_t *infoCnt,
    mach_port_t *object_name) = nullptr;

static kern_return_t hooked_vm_region(
    vm_map_t target_task,
    vm_address_t *address,
    vm_size_t *size,
    vm_region_flavor_t flavor,
    vm_region_info_t info,
    mach_msg_type_number_t *infoCnt,
    mach_port_t *object_name) {
    
    if (!original_vm_region) {
        return KERN_FAILURE;
    }
    
    kern_return_t result;
    vm_address_t current_addr = *address;
    
    // Keep calling vm_region until we find a region that's not protected
    while (true) {
        result = original_vm_region(target_task, &current_addr, size, 
                                    flavor, info, infoCnt, object_name);
        
        if (result != KERN_SUCCESS) {
            return result;
        }
        
        // Check if this region is protected (contains our dylib code)
        bool isProtected = false;
        for (const auto& region : gProtectedRegions) {
            if (current_addr >= region.start && 
                current_addr < region.start + region.size) {
                isProtected = true;
                NSLog(@"[Memory] Hiding protected region: %s at 0x%lx", 
                      region.name.c_str(), (unsigned long)current_addr);
                break;
            }
        }
        
        if (!isProtected) {
            *address = current_addr;
            return result;
        }
        
        // Skip this protected region
        current_addr += *size;
    }
}

// Hook vm_region_64 (used by HK and rosauthhook.dylib on arm64)
static kern_return_t (*original_vm_region_64)(
    vm_map_t target_task,
    vm_address_t *address,
    vm_size_t *size,
    vm_region_flavor_t flavor,
    vm_region_info_t info,
    mach_msg_type_number_t *infoCnt,
    mach_port_t *object_name) = nullptr;

static kern_return_t hooked_vm_region_64(
    vm_map_t target_task,
    vm_address_t *address,
    vm_size_t *size,
    vm_region_flavor_t flavor,
    vm_region_info_t info,
    mach_msg_type_number_t *infoCnt,
    mach_port_t *object_name) {

    if (!original_vm_region_64) {
        return KERN_FAILURE;
    }

    kern_return_t result;
    vm_address_t current_addr = *address;

    while (true) {
        result = original_vm_region_64(target_task, &current_addr, size,
                                       flavor, info, infoCnt, object_name);
        if (result != KERN_SUCCESS) {
            return result;
        }

        bool isProtected = false;
        for (const auto& region : gProtectedRegions) {
            if (current_addr >= region.start &&
                current_addr < region.start + region.size) {
                isProtected = true;
                break;
            }
        }

        if (!isProtected) {
            *address = current_addr;
            return result;
        }

        current_addr += *size;
    }
}

// Hook task_info to hide our memory footprint
static kern_return_t (*original_task_info)(
    task_name_t target_task,
    task_flavor_t flavor,
    task_info_t task_info_out,
    mach_msg_type_number_t *task_info_outCnt) = nullptr;

static kern_return_t hooked_task_info(
    task_name_t target_task,
    task_flavor_t flavor,
    task_info_t task_info_out,
    mach_msg_type_number_t *task_info_outCnt) {
    
    if (!original_task_info) {
        return KERN_FAILURE;
    }
    
    kern_return_t result = original_task_info(target_task, flavor, 
                                              task_info_out, task_info_outCnt);
    
    if (result == KERN_SUCCESS && flavor == TASK_BASIC_INFO) {
        // Reduce reported memory usage to hide our dylib footprint
        task_basic_info_t info = (task_basic_info_t)task_info_out;
        
        // Subtract our dylib memory from reported usage
        size_t ourMemory = 0;
        for (const auto& region : gProtectedRegions) {
            ourMemory += region.size;
        }
        
        if (info->resident_size > ourMemory) {
            info->resident_size -= ourMemory;
        }
        if (info->virtual_size > ourMemory) {
            info->virtual_size -= ourMemory;
        }
        
        NSLog(@"[Memory] Adjusted task_info to hide %zu bytes", ourMemory);
    }
    
    return result;
}

// Register our dylib memory regions as protected
void RegisterOurMemoryRegions() {
    uint32_t count = _dyld_image_count();
    
    for (uint32_t i = 0; i < count; i++) {
        const char* name = _dyld_get_image_name(i);
        if (!name) continue;
        
        std::string nameStr(name);
        std::transform(nameStr.begin(), nameStr.end(), nameStr.begin(), ::tolower);
        
        // Check if this is our dylib
        if (nameStr.find("0xposeidon") != std::string::npos ||
            nameStr.find("poseidon") != std::string::npos ||
            nameStr.find("cheat") != std::string::npos) {
            
            const struct mach_header* header = _dyld_get_image_header(i);
            if (!header) continue;
            
            // Calculate size by walking load commands
            vm_size_t size = 0;
            if (header->magic == MH_MAGIC_64) {
                const struct mach_header_64* header64 = 
                    (const struct mach_header_64*)header;
                const struct load_command* cmd = 
                    (const struct load_command*)(header64 + 1);
                
                for (uint32_t j = 0; j < header64->ncmds; j++) {
                    if (cmd->cmd == LC_SEGMENT_64) {
                        const struct segment_command_64* seg = 
                            (const struct segment_command_64*)cmd;
                        size += seg->vmsize;
                    }
                    cmd = (const struct load_command*)((uint8_t*)cmd + cmd->cmdsize);
                }
            }
            
            ProtectedRegion region;
            region.start = (vm_address_t)header;
            region.size = size;
            region.name = name;
            
            gProtectedRegions.push_back(region);
            
            NSLog(@"[Memory] Protected region registered: %s (0x%lx, %zu bytes)", 
                  name, (unsigned long)region.start, (size_t)size);
        }
    }
}

} // anonymous namespace

void InstallMemoryProtection() {
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        NSLog(@"[Memory] Installing memory protection hooks...");
        
        // Register our memory regions first
        RegisterOurMemoryRegions();
        
        // Try to hook mach functions using Substrate
        void* substrate = dlopen("/Library/Frameworks/CydiaSubstrate.framework/CydiaSubstrate", 
                                 RTLD_LAZY);
        
        if (substrate) {
            typedef void (*MSHookFunction_t)(void*, void*, void**);
            MSHookFunction_t MSHookFunction = 
                (MSHookFunction_t)dlsym(substrate, "MSHookFunction");
            
            if (MSHookFunction) {
                // Hook vm_region
                void* vm_region_ptr = dlsym(RTLD_DEFAULT, "vm_region");
                if (vm_region_ptr) {
                    MSHookFunction(vm_region_ptr, (void*)hooked_vm_region, 
                                  (void**)&original_vm_region);
                    NSLog(@"[Memory] ✅ Hooked vm_region");
                }
                
                // Hook vm_region_64
                void* vm_region_64_ptr = dlsym(RTLD_DEFAULT, "vm_region_64");
                if (vm_region_64_ptr) {
                    MSHookFunction(vm_region_64_ptr, (void*)hooked_vm_region_64,
                                  (void**)&original_vm_region_64);
                    NSLog(@"[Memory] Hooked vm_region_64");
                }

                // Hook task_info
                void* task_info_ptr = dlsym(RTLD_DEFAULT, "task_info");
                if (task_info_ptr) {
                    MSHookFunction(task_info_ptr, (void*)hooked_task_info, 
                                  (void**)&original_task_info);
                    NSLog(@"[Memory] Hooked task_info");
                }
            }
        } else {
            // Non-jailbroken / sideloaded: skip fishhook on vm_region/task_info
            // (HK/client integrity checks are patched statically in the IPA).
            NSLog(@"[Memory] Running without Substrate - static IPA patches active");
        }
        
        NSLog(@"[Memory] 🛡️ Memory protection installed for %zu regions", 
              gProtectedRegions.size());
    });
}

size_t GetProtectedRegionCount() {
    return gProtectedRegions.size();
}

} // namespace MemoryProtection
