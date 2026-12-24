#pragma once
#include "imgui.h"

namespace ui {

namespace col {
// Matte macOS dark charcoal + crisp monochrome white accents (Dev@0xposeidon_c2)
inline constexpr ImU32 BgTopLeft     = IM_COL32(14, 15, 18, 246);
inline constexpr ImU32 BgTopRight    = IM_COL32(14, 15, 18, 246);
inline constexpr ImU32 BgBottomRight = IM_COL32(12, 13, 16, 248);
inline constexpr ImU32 BgBottomLeft  = IM_COL32(12, 13, 16, 248);

inline constexpr ImU32 WindowBg     = IM_COL32(14, 15, 18, 246);
inline constexpr ImU32 WindowBorder = IM_COL32(255, 255, 255, 28);
inline constexpr ImU32 Divider      = IM_COL32(255, 255, 255, 18);

inline constexpr ImU32 Panel        = IM_COL32(18, 19, 22, 255);
inline constexpr ImU32 PanelBorder  = IM_COL32(255, 255, 255, 22);
inline constexpr ImU32 Row          = IM_COL32(26, 27, 31, 255);
inline constexpr ImU32 RowHeld      = IM_COL32(36, 38, 44, 255);
inline constexpr ImU32 RowBorder    = IM_COL32(255, 255, 255, 16);
inline constexpr ImU32 RowSel       = IM_COL32(30, 32, 37, 255);
inline constexpr ImU32 RowSelBorder = IM_COL32(255, 255, 255, 42);
inline constexpr ImU32 NavSel       = IM_COL32(30, 32, 37, 255);

inline constexpr ImU32 Accent       = IM_COL32(255, 255, 255, 255);
inline constexpr ImU32 AccentTrack  = IM_COL32(42, 44, 50, 255);
inline constexpr ImU32 AccentSoft   = IM_COL32(225, 228, 235, 255);
inline constexpr ImU32 SwitchOff    = IM_COL32(52, 54, 60, 255);
inline constexpr ImU32 Knob         = IM_COL32(18, 19, 22, 255);
inline constexpr ImU32 KnobOff      = IM_COL32(206, 210, 218, 255);

inline constexpr ImU32 Chip         = IM_COL32(11, 12, 14, 255);
inline constexpr ImU32 ChipBorder   = IM_COL32(255, 255, 255, 26);

inline constexpr ImU32 DotRed       = IM_COL32(255, 95, 86, 255);
inline constexpr ImU32 DotYellow    = IM_COL32(255, 189, 46, 255);
inline constexpr ImU32 DotGreen     = IM_COL32(39, 201, 63, 255);

inline constexpr ImU32 White        = IM_COL32(255, 255, 255, 255);
inline constexpr ImU32 Black        = IM_COL32(0, 0, 0, 255);
inline constexpr ImU32 Text         = IM_COL32(236, 238, 244, 255);
inline constexpr ImU32 TextDim      = IM_COL32(142, 146, 156, 255);
inline constexpr ImU32 TextFaint    = IM_COL32(94, 98, 108, 255);
}  // namespace col

struct Fonts {
    ImFont* title = nullptr;
    ImFont* body = nullptr;
    ImFont* bodyBold = nullptr;
    ImFont* label = nullptr;
    ImFont* caption = nullptr;
    ImFont* esp = nullptr;
    bool custom = false;
};

Fonts& GetFonts();
void LoadFonts(ImGuiIO& io, float pixelScale, const char* regularTtfPath, const char* boldTtfPath);
void ApplyStyle();
void ApplyQuality(bool low);

}  // namespace ui
