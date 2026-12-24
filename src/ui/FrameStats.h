#pragma once
#include <algorithm>
#include <cmath>

namespace ui {

struct FrameStats {
    float avg = 0.f;
    float min = 0.f;
    float max = 0.f;
    int valid = 0;   // number of finite, non-negative samples that were counted
};

// Pure function. Non-finite and negative samples are skipped, never counted as zero.
inline FrameStats ComputeFrameStats(const float* samples, int count) {
    FrameStats r;
    if (samples == nullptr || count <= 0) return r;
    float sum = 0.f;
    for (int i = 0; i < count; ++i) {
        const float v = samples[i];
        if (!std::isfinite(v) || v < 0.f) continue;
        if (r.valid == 0) {
            r.min = r.max = v;
        } else {
            r.min = std::min(r.min, v);
            r.max = std::max(r.max, v);
        }
        sum += v;
        ++r.valid;
    }
    if (r.valid > 0) r.avg = sum / static_cast<float>(r.valid);
    return r;
}

}  // namespace ui
