#include "ui/Widgets.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "ui/Theme.h"

namespace ui {

namespace {

constexpr float kPi = 3.14159265358979f;
constexpr float kSwitchW = 48.f;
constexpr float kSwitchH = 28.f;
constexpr float kStepBtn = 30.f;
constexpr float kFieldH = 40.f;
constexpr float kOptionH = 40.f;

inline float Clamp01(float v) { return v < 0.f ? 0.f : (v > 1.f ? 1.f : v); }

void StepButton(ImDrawList* dl, float x, float cy, bool plus, bool held) {
    const ImVec2 a(x, cy - kStepBtn * 0.5f), b(x + kStepBtn, cy + kStepBtn * 0.5f);
    dl->AddRectFilled(a, b, held ? col::RowHeld : col::Row, 9.f);
    dl->AddRect(a, b, col::RowBorder, 9.f, 0, 1.f);
    const ImVec2 c(x + kStepBtn * 0.5f, cy);
    dl->AddLine(ImVec2(c.x - 5.f, c.y), ImVec2(c.x + 5.f, c.y), col::Text, 1.6f);
    if (plus) dl->AddLine(ImVec2(c.x, c.y - 5.f), ImVec2(c.x, c.y + 5.f), col::Text, 1.6f);
}

}  // namespace

// ---------------------------------------------------------------------------------------------
// helpers

ImU32 LerpColor(ImU32 a, ImU32 b, float t) {
    const ImVec4 ca = ImGui::ColorConvertU32ToFloat4(a);
    const ImVec4 cb = ImGui::ColorConvertU32ToFloat4(b);
    t = Clamp01(t);
    return ImGui::ColorConvertFloat4ToU32(ImVec4(ca.x + (cb.x - ca.x) * t, ca.y + (cb.y - ca.y) * t,
                                                 ca.z + (cb.z - ca.z) * t, ca.w + (cb.w - ca.w) * t));
}

ImU32 WithAlpha(ImU32 color, float alpha01) {
    const float a = Clamp01(alpha01) * static_cast<float>((color >> IM_COL32_A_SHIFT) & 0xFF);
    return (color & ~IM_COL32_A_MASK) | (static_cast<ImU32>(a + 0.5f) << IM_COL32_A_SHIFT);
}

float Animate(ImGuiID id, float target, float ratePerSecond) {
    float& v = *ImGui::GetStateStorage()->GetFloatRef(id, target);
    if (std::fabs(target - v) < 0.004f) {
        v = target;
        return v;
    }
    const float k = 1.f - std::exp(-ratePerSecond * ImGui::GetIO().DeltaTime);
    v += (target - v) * k;
    Frame().out.animating = true;
    return v;
}

void TextAt(ImDrawList* dl, ImFont* font, ImVec2 pos, ImU32 color, const char* text) {
    ImGui::PushFont(font);
    dl->AddText(ImGui::GetFont(), ImGui::GetFontSize(), pos, color, text);
    ImGui::PopFont();
}

float TextWidth(ImFont* font, const char* text) {
    ImGui::PushFont(font);
    const float w = ImGui::CalcTextSize(text).x;
    ImGui::PopFont();
    return w;
}

float FontHeight(ImFont* font) {
    ImGui::PushFont(font);
    const float h = ImGui::GetFontSize();
    ImGui::PopFont();
    return h;
}

void TextFit(ImDrawList* dl, ImFont* font, ImVec2 pos, ImU32 color, const char* text, float maxWidth) {
    if (maxWidth <= 0.f || text == nullptr) return;
    if (TextWidth(font, text) <= maxWidth) {
        TextAt(dl, font, pos, color, text);
        return;
    }
    char buf[96];
    std::size_t n = std::min<std::size_t>(std::strlen(text), sizeof buf - 4);
    while (n > 1) {
        std::memcpy(buf, text, n);
        std::memcpy(buf + n, "...", 4);
        if (TextWidth(font, buf) <= maxWidth) break;
        --n;
    }
    TextAt(dl, font, pos, color, buf);
}

bool Visible(ImDrawList* dl, float y0, float y1) {
    return y1 >= dl->GetClipRectMin().y - 2.f && y0 <= dl->GetClipRectMax().y + 2.f;
}

// ---------------------------------------------------------------------------------------------
// icons

void DrawIcon(ImDrawList* dl, Icon icon, ImVec2 c, float s, ImU32 color) {
    const float t = std::max(1.3f, s * 0.085f);
    switch (icon) {
        case Icon::Target: {
            dl->AddCircle(c, s * 0.46f, color, 24, t);
            dl->AddCircle(c, s * 0.27f, color, 20, t);
            dl->AddCircleFilled(c, s * 0.09f, color, 12);
            break;
        }
        case Icon::Eye: {
            const float w = s * 0.5f;
            dl->PathClear();
            dl->PathLineTo(ImVec2(c.x - w, c.y));
            dl->PathBezierCubicCurveTo(ImVec2(c.x - w * 0.45f, c.y - s * 0.52f), ImVec2(c.x + w * 0.45f, c.y - s * 0.52f), ImVec2(c.x + w, c.y));
            dl->PathBezierCubicCurveTo(ImVec2(c.x + w * 0.45f, c.y + s * 0.52f), ImVec2(c.x - w * 0.45f, c.y + s * 0.52f), ImVec2(c.x - w, c.y));
            dl->PathStroke(color, ImDrawFlags_Closed, t);
            dl->AddCircle(c, s * 0.15f, color, 14, t);
            break;
        }
        case Icon::Gear: {
            dl->AddCircle(c, s * 0.17f, color, 14, t);
            dl->AddCircle(c, s * 0.33f, color, 18, t);
            for (int i = 0; i < 8; ++i) {
                const float a = static_cast<float>(i) * kPi * 0.25f;
                const ImVec2 d(std::cos(a), std::sin(a));
                dl->AddLine(ImVec2(c.x + d.x * s * 0.33f, c.y + d.y * s * 0.33f),
                            ImVec2(c.x + d.x * s * 0.48f, c.y + d.y * s * 0.48f), color, t);
            }
            break;
        }
        case Icon::Trident: {
            dl->AddLine(ImVec2(c.x, c.y - s * 0.5f), ImVec2(c.x, c.y + s * 0.5f), color, t);
            dl->PathClear();
            dl->PathLineTo(ImVec2(c.x - s * 0.3f, c.y - s * 0.46f));
            dl->PathLineTo(ImVec2(c.x - s * 0.3f, c.y - s * 0.06f));
            dl->PathBezierCubicCurveTo(ImVec2(c.x - s * 0.3f, c.y + s * 0.14f), ImVec2(c.x - s * 0.14f, c.y + s * 0.2f), ImVec2(c.x, c.y + s * 0.2f));
            dl->PathBezierCubicCurveTo(ImVec2(c.x + s * 0.14f, c.y + s * 0.2f), ImVec2(c.x + s * 0.3f, c.y + s * 0.14f), ImVec2(c.x + s * 0.3f, c.y - s * 0.06f));
            dl->PathLineTo(ImVec2(c.x + s * 0.3f, c.y - s * 0.46f));
            dl->PathStroke(color, 0, t);
            break;
        }
        case Icon::Loot: {
            dl->AddRect(ImVec2(c.x - s * 0.4f, c.y - s * 0.2f),
                        ImVec2(c.x + s * 0.4f, c.y + s * 0.37f), color, 2.f, 0, t);
            dl->AddLine(ImVec2(c.x - s * 0.43f, c.y - s * 0.2f),
                        ImVec2(c.x, c.y - s * 0.43f), color, t);
            dl->AddLine(ImVec2(c.x, c.y - s * 0.43f),
                        ImVec2(c.x + s * 0.43f, c.y - s * 0.2f), color, t);
            dl->AddLine(ImVec2(c.x, c.y - s * 0.18f),
                        ImVec2(c.x, c.y + s * 0.35f), color, t);
            break;
        }
    }
}

// ---------------------------------------------------------------------------------------------
// section panel and rows (plain lines inside a panel, no per-row card)

void SectionPanel(ImDrawList* dl, float x, float y, float w, float h, const char* heading) {
    if (!Visible(dl, y, y + h)) return;
    Panel(dl, x, y, w, h, 10.f);
    TextFit(dl, GetFonts().caption, ImVec2(x + 14.f, y + 10.f), col::TextDim, heading, w - 28.f);
}

void Panel(ImDrawList* dl, float x, float y, float w, float h, float rounding) {
    if (!Visible(dl, y, y + h)) return;
    dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), col::Panel, rounding);
    dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), col::PanelBorder, rounding, 0, 1.f);
}

bool ToggleLine(ImDrawList* dl, const char* id, float x, float y, float w, float h, const char* title, bool* value) {
    if (!Visible(dl, y, y + h)) return false;
    const float tx = x + w - kSwitchW - 4.f;
    const float ty = y + (h - kSwitchH) * 0.5f;

    ImGui::PushID(id);
    // Only the toggle switch pill (with comfortable touch margin) is clickable,
    // so touching/scrolling on the feature name never accidentally toggles it.
    ImGui::SetCursorScreenPos(ImVec2(tx - 10.f, y));
    const bool clicked = ImGui::InvisibleButton("##sw", ImVec2(kSwitchW + 18.f, h));
    const bool held = ImGui::IsItemActive();
    if (clicked) *value = !*value;
    const float on = Animate(ImGui::GetID("##on"), *value ? 1.f : 0.f, 22.f);
    ImGui::PopID();

    if (held) dl->AddRectFilled(ImVec2(tx - 6.f, ty - 4.f), ImVec2(tx + kSwitchW + 6.f, ty + kSwitchH + 4.f), WithAlpha(col::White, 0.06f), (kSwitchH + 8.f) * 0.5f);
    TextFit(dl, GetFonts().body, ImVec2(x + 6.f, y + (h - FontHeight(GetFonts().body)) * 0.5f), col::Text, title,
            w - 6.f - kSwitchW - 18.f);
    dl->AddRectFilled(ImVec2(tx, ty), ImVec2(tx + kSwitchW, ty + kSwitchH), LerpColor(col::SwitchOff, col::Accent, on), kSwitchH * 0.5f);
    const float kr = kSwitchH * 0.5f - 3.f;
    dl->AddCircleFilled(ImVec2(tx + 3.f + kr + (kSwitchW - kSwitchH) * on, ty + kSwitchH * 0.5f), kr,
                        LerpColor(col::KnobOff, col::Knob, on), 20);
    return clicked;
}

bool SliderLine(ImDrawList* dl, const char* id, float x, float y, float w, float h, const char* title,
                const char* valueText, float* value, float lo, float hi, float step) {
    if (!Visible(dl, y, y + h)) return false;
    const Fonts& f = GetFonts();
    const float cy = y + h - 22.f;
    const float trackX = x + 6.f + kStepBtn + 10.f;
    const float trackW = std::max(w - 12.f - (kStepBtn + 10.f) * 2.f, 10.f);
    const float trackH = 6.f;

    bool changed = false;
    ImGui::PushID(id);
    ImGui::SetCursorScreenPos(ImVec2(x + 6.f - 3.f, cy - 18.f));
    const bool minus = ImGui::InvisibleButton("##minus", ImVec2(kStepBtn + 6.f, 36.f));
    const bool minusHeld = ImGui::IsItemActive();
    ImGui::SetCursorScreenPos(ImVec2(trackX, cy - 18.f));
    ImGui::InvisibleButton("##track", ImVec2(trackW, 36.f));
    const bool dragging = ImGui::IsItemActive();
    ImGui::SetCursorScreenPos(ImVec2(x + w - 6.f - kStepBtn - 3.f, cy - 18.f));
    const bool plus = ImGui::InvisibleButton("##plus", ImVec2(kStepBtn + 6.f, 36.f));
    const bool plusHeld = ImGui::IsItemActive();
    ImGui::PopID();

    const float before = *value;
    if (minus) *value -= step;
    if (plus) *value += step;
    if (dragging) {
        Frame().out.lockScroll = true;
        const float t = Clamp01((ImGui::GetIO().MousePos.x - trackX) / trackW);
        *value = lo + (hi - lo) * t;
    }
    const float q = (step > 0.f) ? std::round(*value / step) * step : *value;
    *value = std::clamp(q, lo, hi);
    changed = std::abs(*value - before) > 1e-5f;

    const float t = hi > lo ? Clamp01((*value - lo) / (hi - lo)) : 0.f;
    TextFit(dl, f.body, ImVec2(x + 6.f, y + 6.f), col::Text, title, w - 12.f - TextWidth(f.body, valueText) - 10.f);
    TextAt(dl, f.body, ImVec2(x + w - 6.f - TextWidth(f.body, valueText), y + 6.f), col::Text, valueText);

    StepButton(dl, x + 6.f, cy, false, minusHeld);
    StepButton(dl, x + w - 6.f - kStepBtn, cy, true, plusHeld);
    dl->AddRectFilled(ImVec2(trackX, cy - trackH * 0.5f), ImVec2(trackX + trackW, cy + trackH * 0.5f), col::AccentTrack, trackH * 0.5f);
    const float fillW = trackW * t;
    if (fillW > 0.5f) dl->AddRectFilled(ImVec2(trackX, cy - trackH * 0.5f), ImVec2(trackX + fillW, cy + trackH * 0.5f), col::Accent, trackH * 0.5f);
    const float tr = dragging ? 8.f : 7.f;
    dl->AddCircleFilled(ImVec2(trackX + fillW, cy), tr, col::White, 20);
    dl->AddCircle(ImVec2(trackX + fillW, cy), tr, WithAlpha(col::Black, 0.35f), 20, 1.f);
    return changed;
}

bool DropdownField(ImDrawList* dl, const char* id, float x, float y, float w, float h, const char* label,
                   const char* const* options, int count, int* selected) {
    if (!Visible(dl, y, y + h) || options == nullptr || count <= 0 || selected == nullptr) return false;
    const Fonts& f = GetFonts();
    *selected = std::clamp(*selected, 0, count - 1);

    const float fy = y + h - kFieldH;
    bool changed = false;
    ImGui::PushID(id);
    ImGui::SetCursorScreenPos(ImVec2(x + 4.f, fy));
    if (ImGui::InvisibleButton("##field", ImVec2(w - 8.f, kFieldH))) ImGui::OpenPopup("##options");
    const bool held = ImGui::IsItemActive();

    const float popupH = static_cast<float>(count) * kOptionH + 12.f;
    const ImVec2 screen = ImGui::GetIO().DisplaySize;
    float py = fy + kFieldH + 4.f;
    if (py + popupH > screen.y - 8.f) py = std::max(8.f, fy - popupH - 4.f);
    ImGui::SetNextWindowPos(ImVec2(x + 4.f, py));
    ImGui::SetNextWindowSize(ImVec2(w - 8.f, popupH));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.f, 6.f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 14.f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.f);
    ImGui::PushStyleColor(ImGuiCol_Border, col::PanelBorder);
    const ImGuiWindowFlags popupFlags = ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings |
                                        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;
    if (ImGui::BeginPopup("##options", popupFlags)) {
        ImDrawList* pdl = ImGui::GetWindowDrawList();
        const ImVec2 origin = ImGui::GetCursorScreenPos();
        for (int i = 0; i < count; ++i) {
            const float oy = origin.y + static_cast<float>(i) * kOptionH;
            ImGui::PushID(i);
            ImGui::SetCursorScreenPos(ImVec2(origin.x, oy));
            if (ImGui::InvisibleButton("##opt", ImVec2(w - 20.f, kOptionH))) {
                if (*selected != i) {
                    *selected = i;
                    changed = true;
                }
                ImGui::CloseCurrentPopup();
            }
            if (ImGui::IsItemActive()) pdl->AddRectFilled(ImVec2(origin.x, oy), ImVec2(origin.x + w - 20.f, oy + kOptionH), col::RowHeld, 10.f);
            ImGui::PopID();
            const bool sel = i == *selected;
            TextFit(pdl, f.body, ImVec2(origin.x + 10.f, oy + (kOptionH - FontHeight(f.body)) * 0.5f), sel ? col::AccentSoft : col::Text,
                    options[i], w - 20.f - 20.f);
        }
        ImGui::EndPopup();
    }
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(3);
    ImGui::PopID();

    TextFit(dl, f.body, ImVec2(x + 6.f, y + 2.f), col::TextDim, label, w - 12.f);
    const ImVec2 a(x + 4.f, fy), b(x + w - 4.f, fy + kFieldH);
    dl->AddRectFilled(a, b, held ? col::RowHeld : col::Chip, 12.f);
    dl->AddRect(a, b, col::ChipBorder, 12.f, 0, 1.f);
    TextFit(dl, f.body, ImVec2(a.x + 12.f, fy + (kFieldH - FontHeight(f.body)) * 0.5f), col::Text, options[*selected], w - 8.f - 12.f - 38.f);
    const ImVec2 c(b.x - 20.f, fy + kFieldH * 0.5f);
    dl->AddTriangleFilled(ImVec2(c.x - 6.f, c.y - 3.f), ImVec2(c.x + 6.f, c.y - 3.f), ImVec2(c.x, c.y + 5.f), col::Text);
    return changed;
}

bool NavButton(ImDrawList* dl, const char* id, float x, float y, float w, float h, const char* label,
               Icon icon, bool showLabel, float sel01) {
    ImGui::PushID(id);
    ImGui::SetCursorScreenPos(ImVec2(x, y));
    const bool clicked = ImGui::InvisibleButton("##nav", ImVec2(w, h));
    ImGui::PopID();

    const ImU32 fg = LerpColor(col::TextDim, col::Text, sel01);
    const float iconX = showLabel ? x + 14.f + 8.f : x + w * 0.5f;
    DrawIcon(dl, icon, ImVec2(iconX, y + h * 0.5f), 16.f, fg);
    if (showLabel) {
        const Fonts& f = GetFonts();
        TextFit(dl, f.body, ImVec2(x + 14.f + 16.f + 10.f, y + (h - FontHeight(f.body)) * 0.5f), fg, label, w - 58.f);
        if (sel01 > 0.5f) {
            const float cx = x + w - 14.f;
            const float cy = y + h * 0.5f;
            dl->AddLine(ImVec2(cx - 3.f, cy - 4.f), ImVec2(cx + 1.f, cy), col::TextDim, 1.3f);
            dl->AddLine(ImVec2(cx + 1.f, cy), ImVec2(cx - 3.f, cy + 4.f), col::TextDim, 1.3f);
        }
    }
    return clicked;
}

bool IconButton(ImDrawList* dl, const char* id, float x, float y, float size, Icon icon) {
    ImGui::PushID(id);
    ImGui::SetCursorScreenPos(ImVec2(x, y));
    const bool clicked = ImGui::InvisibleButton("##icon", ImVec2(size, size));
    const bool held = ImGui::IsItemActive();
    ImGui::PopID();
    const ImVec2 c(x + size * 0.5f, y + size * 0.5f);
    dl->AddCircleFilled(c, size * 0.5f, held ? col::RowHeld : col::Row, 28);
    dl->AddCircle(c, size * 0.5f, col::RowBorder, 28, 1.f);
    DrawIcon(dl, icon, c, size * 0.5f, col::TextDim);
    return clicked;
}

}  // namespace ui
