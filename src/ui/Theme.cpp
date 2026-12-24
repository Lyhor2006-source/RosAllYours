#include "ui/Theme.h"
#include "ui/EmbeddedFonts.h"

#include <cstdio>

namespace ui {

namespace {

Fonts g_fonts;
int g_quality = -1;

const ImWchar kGlyphRanges[] = {0x0020, 0x007E, 0x00B0, 0x00B0, 0};

bool FileReadable(const char* path) {
    if (path == nullptr || path[0] == '\0') return false;
    std::FILE* fp = std::fopen(path, "rb");
    if (fp == nullptr) return false;
    std::fclose(fp);
    return true;
}

ImVec4 V(ImU32 c) { return ImGui::ColorConvertU32ToFloat4(c); }

}  // namespace

Fonts& GetFonts() { return g_fonts; }

void LoadFonts(ImGuiIO& io, float pixelScale, const char* regularTtfPath, const char* boldTtfPath) {
    const float s = pixelScale >= 1.f ? pixelScale : 1.f;
    io.FontGlobalScale = 1.f / s;

    const bool haveRegularFile = FileReadable(regularTtfPath);
    const bool haveBoldFile = FileReadable(boldTtfPath);

    auto make = [&](const char* path, bool haveFile, const void* memData, std::size_t memSize, float px) -> ImFont* {
        if (haveFile) {
            ImFontConfig cfg;
            cfg.OversampleH = 1;
            cfg.OversampleV = 1;
            cfg.PixelSnapH = false;
            cfg.GlyphRanges = kGlyphRanges;
            if (ImFont* f = io.Fonts->AddFontFromFileTTF(path, px * s, &cfg)) return f;
        }
        if (memData && memSize > 0) {
            ImFontConfig cfg;
            cfg.FontDataOwnedByAtlas = false;
            cfg.OversampleH = 1;
            cfg.OversampleV = 1;
            cfg.PixelSnapH = false;
            cfg.GlyphRanges = kGlyphRanges;
            if (ImFont* f = io.Fonts->AddFontFromMemoryTTF(const_cast<void*>(memData), static_cast<int>(memSize), px * s, &cfg)) {
                return f;
            }
        }
        ImFontConfig cfg;
        cfg.SizePixels = px * s;
        cfg.GlyphRanges = kGlyphRanges;
        return io.Fonts->AddFontDefault(&cfg);
    };

    g_fonts.title    = make(boldTtfPath, haveBoldFile, fonts::kJetBrainsMonoBold, fonts::kJetBrainsMonoBoldSize, 17.f);
    g_fonts.body     = make(regularTtfPath, haveRegularFile, fonts::kJetBrainsMonoRegular, fonts::kJetBrainsMonoRegularSize, 15.f);
    g_fonts.bodyBold = make(boldTtfPath, haveBoldFile, fonts::kJetBrainsMonoBold, fonts::kJetBrainsMonoBoldSize, 15.f);
    g_fonts.label    = make(boldTtfPath, haveBoldFile, fonts::kJetBrainsMonoBold, fonts::kJetBrainsMonoBoldSize, 12.f);
    g_fonts.caption  = make(regularTtfPath, haveRegularFile, fonts::kJetBrainsMonoRegular, fonts::kJetBrainsMonoRegularSize, 11.f);
    g_fonts.esp      = make(regularTtfPath, haveRegularFile, fonts::kJetBrainsMonoRegular, fonts::kJetBrainsMonoRegularSize, 10.f);
    g_fonts.custom   = true;
    io.FontDefault   = g_fonts.body;
    io.Fonts->Flags |= ImFontAtlasFlags_NoMouseCursors;
}

void ApplyQuality(bool low) {
    const int want = low ? 1 : 0;
    if (g_quality == want) return;
    g_quality = want;
    ImGuiStyle& s = ImGui::GetStyle();
    s.AntiAliasedLines = !low;
    s.CircleTessellationMaxError = low ? 1.2f : 0.6f;
}

void ApplyStyle() {
    ImGuiStyle& s = ImGui::GetStyle();
    s = ImGuiStyle();
    g_quality = -1;

    s.WindowPadding = ImVec2(0.f, 0.f);
    s.FramePadding = ImVec2(0.f, 0.f);
    s.ItemSpacing = ImVec2(0.f, 0.f);
    s.ItemInnerSpacing = ImVec2(8.f, 0.f);
    s.TouchExtraPadding = ImVec2(4.f, 4.f);

    s.WindowRounding = 0.f;
    s.ChildRounding = 0.f;
    s.ScrollbarRounding = 2.f;
    s.ScrollbarSize = 3.f;

    s.WindowBorderSize = 0.f;
    s.ChildBorderSize = 0.f;
    s.FrameBorderSize = 0.f;

    s.AntiAliasedLines = true;
    s.AntiAliasedFill = true;
    s.CircleTessellationMaxError = 0.6f;

    ImVec4* c = s.Colors;
    c[ImGuiCol_Text] = V(col::Text);
    c[ImGuiCol_TextDisabled] = V(col::TextFaint);
    c[ImGuiCol_WindowBg] = ImVec4(0.f, 0.f, 0.f, 0.f);
    c[ImGuiCol_ChildBg] = ImVec4(0.f, 0.f, 0.f, 0.f);
    c[ImGuiCol_PopupBg] = ImVec4(0.086f, 0.086f, 0.098f, 1.f);
    c[ImGuiCol_Border] = ImVec4(1.f, 1.f, 1.f, 0.14f);
    c[ImGuiCol_BorderShadow] = ImVec4(0.f, 0.f, 0.f, 0.f);
    c[ImGuiCol_ScrollbarBg] = ImVec4(0.f, 0.f, 0.f, 0.f);
    c[ImGuiCol_ScrollbarGrab] = ImVec4(1.f, 1.f, 1.f, 0.28f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(1.f, 1.f, 1.f, 0.40f);
    c[ImGuiCol_ScrollbarGrabActive] = ImVec4(1.f, 1.f, 1.f, 0.55f);
}

}  // namespace ui
