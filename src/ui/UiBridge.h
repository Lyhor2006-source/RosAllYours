#pragma once

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace ui {

struct UiModel;

struct Insets {
    float top = 0.f;
    float left = 0.f;
    float bottom = 0.f;
    float right = 0.f;
};

struct FrameInput {
    Insets safeArea;
    float keyboardHeight = 0.f;
    float scrollDeltaY = 0.f;
    const char* backendName = "METAL";
    float targetFps = 60.f;
    bool lowQuality = false;
};

struct FrameOutput {
    bool lockScroll = false;
    bool atTop = false;
    bool atBottom = false;
    bool animating = false;
};

struct FrameContext {
    FrameInput in;
    FrameOutput out;
};

FrameContext& Frame();

// Implemented in MetalOverlay.mm
std::string ReadClipboardText();
void WriteClipboardText(const char* text);
void SaveUiPreferences(const UiModel& model);
bool LoadUiPreferences(UiModel& model);

class LogBuffer {
public:
    void Add(std::string line) {
        lines_.push_back(std::move(line));
        if (lines_.size() > kMaxLines) lines_.erase(lines_.begin());
    }
    const std::vector<std::string>& Lines() const { return lines_; }

private:
    static constexpr std::size_t kMaxLines = 64;
    std::vector<std::string> lines_;
};

}  // namespace ui
