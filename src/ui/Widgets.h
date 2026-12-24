#pragma once
#include "imgui.h"
#include "ui/UiBridge.h"

// Custom-drawn, touch-sized pieces. Everything is drawn with ImDrawList (no icon font) at explicit
// screen positions. Rows outside the current clip rect are skipped entirely (no draw, no hit test),
// so cost scales with what is on screen, not with the length of the page. Text must be Latin-1.

namespace ui {

enum class Icon { Target, Eye, Gear, Trident, Loot };

void DrawIcon(ImDrawList* dl, Icon icon, ImVec2 center, float size, ImU32 color);

ImU32 LerpColor(ImU32 a, ImU32 b, float t);
ImU32 WithAlpha(ImU32 color, float alpha01);

// Frame-rate independent ease toward target; state is stored per ImGui window under id.
// Snaps to target when close, and sets Frame().out.animating while it is still moving so the
// host knows it must keep rendering.
float Animate(ImGuiID id, float target, float ratePerSecond);

void TextAt(ImDrawList* dl, ImFont* font, ImVec2 pos, ImU32 color, const char* text);
// Ellipsizes (ASCII) so the text never exceeds maxWidth.
void TextFit(ImDrawList* dl, ImFont* font, ImVec2 pos, ImU32 color, const char* text, float maxWidth);
float TextWidth(ImFont* font, const char* text);
float FontHeight(ImFont* font);

// True when the vertical span intersects the draw list's clip rect.
bool Visible(ImDrawList* dl, float y0, float y1);

void Panel(ImDrawList* dl, float x, float y, float w, float h, float rounding = 22.f);
// Panel with a dim heading (pass it already upper-case) at its top-left.
void SectionPanel(ImDrawList* dl, float x, float y, float w, float h, const char* heading);

// Rows are plain lines inside a panel. id must be unique within the window. All return true on a change.
bool ToggleLine(ImDrawList* dl, const char* id, float x, float y, float w, float h, const char* title, bool* value);
// Title and value text on top; below it [-] track [+]. The track drags; the buttons step by one `step`.
bool SliderLine(ImDrawList* dl, const char* id, float x, float y, float w, float h, const char* title,
                const char* valueText, float* value, float lo, float hi, float step);
// Dim label above a dark field with a down triangle; tapping opens a popup list. The row is h tall, the field is 40.
bool DropdownField(ImDrawList* dl, const char* id, float x, float y, float w, float h, const char* label,
                   const char* const* options, int count, int* selected);

// Sidebar entry: icon plus optional label. sel01 is how selected it is (0..1) for the text colour.
bool NavButton(ImDrawList* dl, const char* id, float x, float y, float w, float h, const char* label,
               Icon icon, bool showLabel, float sel01);
bool IconButton(ImDrawList* dl, const char* id, float x, float y, float size, Icon icon);

}  // namespace ui
