#pragma once

#include <algorithm>
#include <cstdio>
#include <memory>
#include <string>

namespace Poseidon {

// The stance trace can exceed the former 8 KiB clipboard buffer. Preserve
// complete files within the limit and explicitly report any larger export.
inline bool AppendDiagnosticFile(std::string& output, const char* label,
                                 const std::string& path,
                                 size_t limit = 1024 * 1024) {
    std::unique_ptr<std::FILE, decltype(&std::fclose)> file(
        std::fopen(path.c_str(), "rb"), &std::fclose);
    if (!file) return false;
    std::string data;
    char buffer[4096];
    while (data.size() < limit) {
        const size_t count = std::fread(
            buffer, 1, std::min(sizeof(buffer), limit - data.size()), file.get());
        data.append(buffer, count);
        if (count == 0) break;
    }
    const bool failed = std::ferror(file.get()) != 0;
    const bool truncated = !failed && std::fgetc(file.get()) != EOF;
    if (data.empty() && !failed && !truncated) return false;
    if (!output.empty()) output += "\n---\n";
    output += label;
    output += '\n';
    output += data;
    if (failed) output += "\n[export read error]\n";
    if (truncated) {
        output += "\n[export truncated after ";
        output += std::to_string(limit);
        output += " bytes; retrieve the original file]\n";
    }
    return true;
}

} // namespace Poseidon
