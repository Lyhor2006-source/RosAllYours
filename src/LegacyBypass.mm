#import "LegacyBypass.h"
#include "fishhook.h"

#import <Foundation/Foundation.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <mutex>
#include <string>
#include <unistd.h>

namespace LegacyBypass {
namespace {

int (*orig_open)(const char*, int, ...) = nullptr;
FILE* (*orig_fopen)(const char*, const char*) = nullptr;
std::string gOrigClientPath;

bool ShouldRedirect(const char* path) {
    if (!path || gOrigClientPath.empty()) return false;
    const size_t len = std::strlen(path);
    static const char kSuffix[] = "/client.app/client";
    const size_t sLen = sizeof(kSuffix) - 1;
    return len >= sLen && std::strcmp(path + (len - sLen), kSuffix) == 0;
}

int hook_open(const char* path, int oflag, ...) {
    mode_t mode = 0;
    if (oflag & O_CREAT) {
        va_list ap;
        va_start(ap, oflag);
        mode = static_cast<mode_t>(va_arg(ap, int));
        va_end(ap);
    }
    const char* target = ((oflag & O_ACCMODE) == O_RDONLY && ShouldRedirect(path))
                             ? gOrigClientPath.c_str()
                             : path;
    return (oflag & O_CREAT) ? orig_open(target, oflag, mode) : orig_open(target, oflag);
}

FILE* hook_fopen(const char* path, const char* mode) {
    const char* target = (mode && mode[0] == 'r' && ShouldRedirect(path))
                             ? gOrigClientPath.c_str()
                             : path;
    return orig_fopen(target, mode);
}

} // namespace

void Init() {
    static std::once_flag once;
    std::call_once(once, []() {
        NSString* bundleId = [[NSBundle mainBundle] bundleIdentifier];
        if (!bundleId || ![bundleId containsString:@"net.roslegacy.ios"]) {
            return;
        }
        NSString* origPath = [[NSBundle mainBundle] pathForResource:@"client_orig" ofType:nil];
        if (!origPath || origPath.length == 0) {
            return;
        }
        gOrigClientPath = [origPath UTF8String];
        struct rebinding rebindings[] = {
            {"open", reinterpret_cast<void*>(hook_open), reinterpret_cast<void**>(&orig_open)},
            {"fopen", reinterpret_cast<void*>(hook_fopen), reinterpret_cast<void**>(&orig_fopen)},
        };
        rebind_symbols(rebindings, 2);
    });
}

} // namespace LegacyBypass
