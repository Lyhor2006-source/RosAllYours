#include "ui/MenuUi.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <unordered_set>

#include "CheatConfig.h"
#include "DeviceIdSpoofer.h"
#include "KeyAuth.h"
#include "PythonBridge.h"
#include "imgui.h"
#include "ui/Theme.h"
#include "ui/Widgets.h"

namespace ui {

FrameContext& Frame() {
    static FrameContext ctx;
    return ctx;
}

namespace {

constexpr float kWinRounding   = 14.f;
constexpr float kTitleBarH     = 40.f;
constexpr float kStatusBarH    = 26.f;
constexpr float kSidebarWide   = 136.f;
constexpr float kSidebarRail   = 52.f;
constexpr float kWideFrom      = 600.f;
constexpr float kTwoColumnFrom = 440.f;
constexpr float kGap           = 12.f;
constexpr float kRowGap        = 4.f;
constexpr float kNavH          = 38.f;

constexpr float kPanelPad      = 10.f;
constexpr float kHeadingH      = 28.f;
constexpr float kToggleH       = 40.f;
constexpr float kSliderH       = 62.f;
constexpr float kDropdownH     = 72.f;

constexpr const char* kWindowTitle = "Dev@0xposeidon_c2";

struct NavEntry {
    const char* id;
    const char* label;
    Icon icon;
};
constexpr NavEntry kNav[] = {
    {"nav_esp",      "ESP",      Icon::Eye},
    {"nav_aimbot",   "Aimbot",   Icon::Target},
    {"nav_memory",   "Memory",   Icon::Trident},
    {"nav_loot",     "Loot",     Icon::Loot},
    {"nav_settings", "Settings", Icon::Gear},
};
constexpr int kNavCount = static_cast<int>(sizeof kNav / sizeof kNav[0]);

int TabIndex(Tab t) { return std::clamp(static_cast<int>(t), 0, kNavCount - 1); }

void RowDivider(ImDrawList* dl, float x, float y, float w) {
    if (!Visible(dl, y - 1.f, y + 1.f)) return;
    dl->AddLine(ImVec2(x + 4.f, y), ImVec2(x + w - 4.f, y), col::Divider, 1.f);
}

bool ActionButton(ImDrawList* dl, const char* id, float x, float y, float w, float h,
                  const char* label, bool primary) {
    if (!Visible(dl, y, y + h)) return false;
    const ImVec2 p0(x, y), p1(x + w, y + h);
    ImGui::SetCursorScreenPos(p0);
    const bool clicked = ImGui::InvisibleButton(id, ImVec2(w, h));
    const bool held = ImGui::IsItemActive();
    const ImU32 fill = primary ? (held ? col::AccentSoft : col::Accent) : (held ? col::RowHeld : col::Row);
    const ImU32 textCol = primary ? col::Black : col::Text;
    const ImU32 border = primary ? col::White : col::PanelBorder;
    dl->AddRectFilled(p0, p1, fill, 9.f);
    dl->AddRect(p0, p1, border, 9.f, 0, 1.f);
    const Fonts& f = GetFonts();
    const float tw = TextWidth(f.bodyBold, label);
    const float th = FontHeight(f.bodyBold);
    TextAt(dl, f.bodyBold, ImVec2(x + (w - tw) * 0.5f, y + (h - th) * 0.5f), textCol, label);
    return clicked;
}

void DrawSidebar(ImDrawList* dl, UiModel& m, float x, float y, float w, float h, bool wide, bool authorized) {
    dl->AddLine(ImVec2(x + w, y), ImVec2(x + w, y + h), col::Divider, 1.f);
    if (!authorized) return;

    const float navX = x + 8.f;
    const float navW = w - 16.f;
    const float navTop = y + 10.f;
    const float idx = Animate(ImGui::GetID("##nav_idx"), static_cast<float>(TabIndex(m.tab)), 18.f);
    const float hy = navTop + idx * (kNavH + kRowGap);
    dl->AddRectFilled(ImVec2(navX, hy), ImVec2(navX + navW, hy + kNavH), col::NavSel, 10.f);
    dl->AddRect(ImVec2(navX, hy), ImVec2(navX + navW, hy + kNavH), col::PanelBorder, 10.f, 0, 1.f);

    for (int i = 0; i < kNavCount; ++i) {
        const float sel = std::clamp(1.f - std::abs(idx - static_cast<float>(i)), 0.f, 1.f);
        if (NavButton(dl, kNav[i].id, navX, navTop + static_cast<float>(i) * (kNavH + kRowGap),
                      navW, kNavH, kNav[i].label, kNav[i].icon, wide, sel)) {
            m.tab = static_cast<Tab>(i);
        }
    }
}

float DrawLicensePage(ImDrawList* dl, float ox, float oy, float cw) {
    static char sKeyBuf[128] = "";
    const float cardW = std::min(cw, 440.f);
    const float x = ox + std::max(0.f, (cw - cardW) * 0.5f);
    const float cardH = 252.f;
    SectionPanel(dl, x, oy, cardW, cardH, "0xposeidon LICENSE");

    const Fonts& f = GetFonts();
    const float rx = x + kPanelPad + 4.f;
    const float rw = cardW - (kPanelPad + 4.f) * 2.f;
    float ry = oy + kPanelPad + kHeadingH + 4.f;

    const float boxH = 40.f;
    dl->AddRectFilled(ImVec2(rx, ry), ImVec2(rx + rw, ry + boxH), col::Chip, 9.f);
    dl->AddRect(ImVec2(rx, ry), ImVec2(rx + rw, ry + boxH), col::ChipBorder, 9.f, 0, 1.f);
    const char* keyDisplay = (sKeyBuf[0] != '\0') ? sKeyBuf : "Tap Paste to insert license key...";
    const ImU32 keyCol = (sKeyBuf[0] != '\0') ? col::Text : col::TextFaint;
    TextFit(dl, f.body, ImVec2(rx + 12.f, ry + (boxH - FontHeight(f.body)) * 0.5f), keyCol, keyDisplay, rw - 24.f);
    ry += boxH + 10.f;

    const float btnH = 40.f;
    const float pasteW = 96.f;
    const float actW = std::max(rw - pasteW - 10.f, 96.f);
    if (ActionButton(dl, "##paste_key", rx, ry, pasteW, btnH, "Paste", false)) {
        std::string clip = ReadClipboardText();
        if (!clip.empty()) {
            std::snprintf(sKeyBuf, sizeof sKeyBuf, "%s", clip.c_str());
        }
    }
    if (!KeyAuth::IsBusy()) {
        if (ActionButton(dl, "##activate_key", rx + pasteW + 10.f, ry, actW, btnH, "Activate Key", true)) {
            KeyAuth::Activate(sKeyBuf);
        }
    } else {
        ActionButton(dl, "##activate_busy", rx + pasteW + 10.f, ry, actW, btnH, "Verifying...", false);
    }
    ry += btnH + 12.f;

    char statusLine[192];
    std::snprintf(statusLine, sizeof statusLine, "Status: %s", KeyAuth::GetStatusMessage());
    TextFit(dl, f.caption, ImVec2(rx, ry), col::TextDim, statusLine, rw);
    ry += FontHeight(f.caption) + 6.f;

    char hwidLine[192];
    std::snprintf(hwidLine, sizeof hwidLine, "HWID: %s", KeyAuth::GetDeviceId());
    TextFit(dl, f.caption, ImVec2(rx, ry), col::TextFaint, hwidLine, rw);
    ry += FontHeight(f.caption) + 10.f;

    if (ActionButton(dl, "##copy_hwid", rx, ry, rw, 34.f, "Copy HWID", false)) {
        WriteClipboardText(KeyAuth::GetDeviceId());
    }

    return oy + cardH + kGap;
}

// ------------------------------------------------------------------------------------------
// ESP page (matches screenshot: PLAYER ESP left, DISPLAY right)

constexpr int kTriggerModeCount = static_cast<int>(sizeof UiModel::kTriggerModes / sizeof UiModel::kTriggerModes[0]);
constexpr int kTargetBoneCount  = static_cast<int>(sizeof UiModel::kTargetBones / sizeof UiModel::kTargetBones[0]);
constexpr int kBoxStyleCount    = static_cast<int>(sizeof UiModel::kBoxStyles / sizeof UiModel::kBoxStyles[0]);
constexpr int kLineOriginCount  = static_cast<int>(sizeof UiModel::kLineOrigins / sizeof UiModel::kLineOrigins[0]);

float SectionPlayerEsp(ImDrawList* dl, UiModel& m, float x, float y, float w) {
    m.espLineOrigin = std::clamp(m.espLineOrigin, 0, kLineOriginCount - 1);
    const float h = kPanelPad * 2.f + kHeadingH + kToggleH * 10.f + kDropdownH;
    SectionPanel(dl, x, y, w, h, "PLAYER ESP");
    const float rx = x + kPanelPad, rw = w - kPanelPad * 2.f;
    float ry = y + kPanelPad + kHeadingH;

    ToggleLine(dl, "esp_master", rx, ry, rw, kToggleH, "ESP", &m.espMaster);
    ry += kToggleH; RowDivider(dl, rx, ry, rw);
    ToggleLine(dl, "esp_box", rx, ry, rw, kToggleH, "Boxes", &m.espShowBox);
    ry += kToggleH;
    ToggleLine(dl, "esp_skel", rx, ry, rw, kToggleH, "Skeleton", &m.espSkeleton);
    ry += kToggleH;
    ToggleLine(dl, "esp_hp", rx, ry, rw, kToggleH, "Health", &m.espHealthBar);
    ry += kToggleH;
    ToggleLine(dl, "esp_name", rx, ry, rw, kToggleH, "Name", &m.espPlayerName);
    ry += kToggleH;
    ToggleLine(dl, "esp_dist", rx, ry, rw, kToggleH, "Distance", &m.espDistance);
    ry += kToggleH;
    ToggleLine(dl, "esp_arrows", rx, ry, rw, kToggleH, "Arrow", &m.espEdgeArrows);
    ry += kToggleH;
    ToggleLine(dl, "esp_lines", rx, ry, rw, kToggleH, "Lines", &m.espLines);
    ry += kToggleH;
    DropdownField(dl, "line_origin", rx, ry, rw, kDropdownH, "Line Config", UiModel::kLineOrigins, kLineOriginCount, &m.espLineOrigin);
    ry += kDropdownH;
    ToggleLine(dl, "esp_hide_bots", rx, ry, rw, kToggleH, "Hide Bots", &m.espHideBots);
    ry += kToggleH;
    ToggleLine(dl, "esp_count", rx, ry, rw, kToggleH, "Player Count", &m.espEnemyCount);
    return y + h;
}

float SectionDisplay(ImDrawList* dl, UiModel& m, float x, float y, float w) {
    const float h = kPanelPad * 2.f + kHeadingH + kSliderH + kDropdownH + kToggleH;
    SectionPanel(dl, x, y, w, h, "DISPLAY");
    const float rx = x + kPanelPad, rw = w - kPanelPad * 2.f;
    float ry = y + kPanelPad + kHeadingH;
    if (!std::isfinite(m.espRange)) m.espRange = 600.f;
    m.espRange = std::clamp(m.espRange, 50.f, 600.f);
    char v[24];
    std::snprintf(v, sizeof v, "%dm", static_cast<int>(m.espRange));
    SliderLine(dl, "esp_range", rx, ry, rw, kSliderH, "ESP Range", v, &m.espRange, 50.f, 600.f, 10.f);
    ry += kSliderH; RowDivider(dl, rx, ry, rw);
    DropdownField(dl, "box_style", rx, ry, rw, kDropdownH, "Box Style", UiModel::kBoxStyles, kBoxStyleCount, &m.espBoxStyle);
    ry += kDropdownH;
    ToggleLine(dl, "esp_xray", rx, ry, rw, kToggleH, "X-Ray Body", &m.espXRay);
    return y + h;
}

float DrawMemoryPage(ImDrawList* dl, UiModel& m, float ox, float oy, float cw) {
    const bool two = cw >= kTwoColumnFrom;
    const float colW = two ? (cw - kGap) * 0.5f : cw;
    const float xr = ox + colW + kGap;

    // Left column: MODEL SCALE
    const bool showEnemySize = m.enemyModelScaleEnabled;
    const bool showPlayerSize = m.playerModelScaleEnabled;
    const bool showGunSize = m.gunScaleEnabled;
    const float h = kPanelPad * 2.f + kHeadingH + 3.f * kToggleH +
                    (showEnemySize ? kSliderH : 0.f) + (showPlayerSize ? kSliderH : 0.f) +
                    (showGunSize ? kSliderH : 0.f);
    SectionPanel(dl, ox, oy, colW, h, "MODEL SCALE");
    const float rx = ox + kPanelPad, rw = colW - kPanelPad * 2.f;
    float ry = oy + kPanelPad + kHeadingH;
    char v[24];
    if (!std::isfinite(m.enemyModelScale)) m.enemyModelScale = 1.f;
    if (!std::isfinite(m.playerModelScale)) m.playerModelScale = 1.f;
    if (!std::isfinite(m.gunScale)) m.gunScale = 1.f;
    const float minScale = Poseidon::kMinModelScale;
    const float maxScale = Poseidon::kMaxModelScale;
    m.enemyModelScale = std::clamp(m.enemyModelScale, minScale, maxScale);
    m.playerModelScale = std::clamp(m.playerModelScale, minScale, maxScale);
    m.gunScale = std::clamp(m.gunScale, minScale, maxScale);
    ToggleLine(dl, "enemy_model_scale_enabled", rx, ry, rw, kToggleH, "Enemy Scale", &m.enemyModelScaleEnabled);
    ry += kToggleH;
    if (showEnemySize) {
        if (m.enemyModelScaleEnabled) {
            std::snprintf(v, sizeof v, "%.2fx", m.enemyModelScale);
            SliderLine(dl, "enemy_model_scale", rx, ry, rw, kSliderH, "Enemy Size", v, &m.enemyModelScale, minScale, maxScale, 0.05f);
        }
        ry += kSliderH;
    }
    ToggleLine(dl, "player_model_scale_enabled", rx, ry, rw, kToggleH, "Player Scale", &m.playerModelScaleEnabled);
    ry += kToggleH;
    if (showPlayerSize && m.playerModelScaleEnabled) {
        std::snprintf(v, sizeof v, "%.2fx", m.playerModelScale);
        SliderLine(dl, "player_model_scale", rx, ry, rw, kSliderH, "Player Size", v, &m.playerModelScale, minScale, maxScale, 0.05f);
    }
    if (showPlayerSize) ry += kSliderH;
    ToggleLine(dl, "gun_scale_enabled", rx, ry, rw, kToggleH, "Gun Scale", &m.gunScaleEnabled);
    ry += kToggleH;
    if (showGunSize && m.gunScaleEnabled) {
        std::snprintf(v, sizeof v, "%.2fx", m.gunScale);
        SliderLine(dl, "gun_scale", rx, ry, rw, kSliderH, "Gun Size", v, &m.gunScale, minScale, maxScale, 0.05f);
    }
    m.freezeThrownBombs = false;
    const float yl = oy + h + kGap;

    // Right column: MOVEMENT + ENVIRONMENT
    const float colX = two ? xr : ox;
    const float rrx = colX + kPanelPad, rrw = colW - kPanelPad * 2.f;
    float yr = two ? oy : yl;

    const bool showSpeedSlider = m.speedHackEnabled;
    const bool showFlySlider = m.flyEnabled;
    const float movH = kPanelPad * 2.f + kHeadingH + kToggleH * 4.f +
                       (showSpeedSlider ? kSliderH : 0.f) +
                       (showFlySlider ? kSliderH * 2.f : 0.f) + 42.f;
    SectionPanel(dl, colX, yr, colW, movH, "MOVEMENT");
    float mry = yr + kPanelPad + kHeadingH;
    ToggleLine(dl, "speed_hack_enabled", rrx, mry, rrw, kToggleH, "Speed Hack", &m.speedHackEnabled);
    mry += kToggleH;
    if (showSpeedSlider) {
        std::snprintf(v, sizeof v, "%.1fx", m.speedHackScale);
        SliderLine(dl, "speed_hack_scale", rrx, mry, rrw, kSliderH, "Speed", v, &m.speedHackScale, 1.0f, 100.0f, 0.5f);
        mry += kSliderH;
    }
    ToggleLine(dl, "wall_walk_enabled", rrx, mry, rrw, kToggleH, "Wall Hack", &m.wallWalkEnabled);
    mry += kToggleH;
    ToggleLine(dl, "no_fall_damage_enabled", rrx, mry, rrw, kToggleH, "No Fall Damage", &m.noFallDamageEnabled);
    mry += kToggleH;
    if (ToggleLine(dl, "fly_enabled", rrx, mry, rrw, kToggleH, "Fly", &m.flyEnabled)) {
        if (!m.flyEnabled) m.flyVertical = 0.0f;
    }
    mry += kToggleH;
    if (showFlySlider) {
        std::snprintf(v, sizeof v, "%.0f", m.flySpeed);
        SliderLine(dl, "fly_speed", rrx, mry, rrw, kSliderH, "Fly Speed", v, &m.flySpeed, 1.0f, 100.0f, 1.0f);
        mry += kSliderH;
        std::snprintf(v, sizeof v, "%.0f", m.flyVerticalSpeed);
        SliderLine(dl, "fly_vertical_speed", rrx, mry, rrw, kSliderH, "Up/Down Speed", v, &m.flyVerticalSpeed, 1.0f, 150.0f, 1.0f);
        mry += kSliderH;
    }
    mry += 6.f;
    {
        static double sMoveDebugCopiedUntil = 0.0;
        const char* dbgLabel = (ImGui::GetTime() < sMoveDebugCopiedUntil) ? "Debug Copied!" : "Copy Move Debug";
        if (ActionButton(dl, "##copy_move_dbg", rrx, mry, rrw, 34.f, dbgLabel, false)) {
            if (Poseidon::PythonBridge::Instance().ExportErrorLog()) {
                sMoveDebugCopiedUntil = ImGui::GetTime() + 2.5;
            }
        }
    }
    yr += movH + kGap;

    const float envH = kPanelPad * 2.f + kHeadingH + kToggleH;
    SectionPanel(dl, colX, yr, colW, envH, "ENVIRONMENT");
    ToggleLine(dl, "no_grass", rrx, yr + kPanelPad + kHeadingH, rrw, kToggleH, "No Grass", &m.noGrass);
    yr += envH + kGap;

    return std::max(yl, yr);
}

float DrawEspPage(ImDrawList* dl, UiModel& m, float ox, float oy, float cw) {
    const bool two = cw >= kTwoColumnFrom;
    const float colW = two ? (cw - kGap) * 0.5f : cw;
    const float xr = ox + colW + kGap;

    float yl = SectionPlayerEsp(dl, m, ox, oy, colW) + kGap;
    float yr = two ? oy : yl;
    yr = SectionDisplay(dl, m, two ? xr : ox, yr, colW) + kGap;
    return std::max(yl, yr);
}

struct BuiltinLootEntry {
    int kind;
    int propId;
    const char* name;
};

static const BuiltinLootEntry kBuiltinLootCatalog[] = {
    // Guns (1)
    {1, 300, "Compound Bow"}, {1, 1001, "M4A1"}, {1, 1002, "AKM"}, {1, 1003, "M870"},
    {1, 1004, "M1887"}, {1, 1005, "AA12"}, {1, 1006, "AWM"}, {1, 1007, "Barrett"},
    {1, 1008, "M249"}, {1, 1009, "M14EBR"}, {1, 1010, "AR15"}, {1, 1011, "MP7"},
    {1, 1012, "PP19"}, {1, 1013, "Thompson"}, {1, 1014, "G18C"}, {1, 1015, "Desert Eagle"},
    {1, 1016, "AS VAL"}, {1, 1017, "Vector"}, {1, 1018, "P90"}, {1, 1019, "SAIGA-12"},
    {1, 1020, "WRO"}, {1, 1021, "SVD"}, {1, 1022, "M110"}, {1, 1023, "ACR"},
    {1, 1024, "AN94"}, {1, 1025, "MP5"}, {1, 1026, "AUG"}, {1, 1027, "QBU88"},
    {1, 1030, "Launcher"}, {1, 1031, "RPG"}, {1, 1036, "Kar98k"}, {1, 1040, "Crossbow"},
    {1, 1042, "QBZ"}, {1, 1044, "DSR-1"}, {1, 1050, "M134"}, {1, 1094, "M16A4"},
    {1, 90050, "Healer"},
    // Ammo (2)
    {2, 322, "RPG"}, {2, 325, "Grenade"}, {2, 1101, "SG Ammo"}, {2, 1102, "Rifle Ammo"},
    {2, 1103, "SR Ammo"}, {2, 1104, "SMG Ammo"}, {2, 1105, "Pistol Ammo"}, {2, 1106, "RPG"},
    {2, 1107, "Grenade"}, {2, 1108, "Vehicle-mounted Ammo"}, {2, 1109, "Bolts"},
    {2, 1120, "Storm Ammo"}, {2, 2502, "Rifle Ammo"}, {2, 3502, "Rocket Shell"},
    {2, 3504, "Launcher Ammo"}, {2, 3509, "Anti-tank missiles"}, {2, 3603, "Antiviral Napalm"},
    {2, 3902, "Train Cannon Shell"}, {2, 3903, "Train Machine Gun Ammo"}, {2, 90051, "Healer Ammo"},
    // Scopes (3)
    {3, 1270, "4x Scope - Bolt"}, {3, 1271, "Red Dot Sight"}, {3, 1272, "Holo-sight"},
    {3, 1273, "2x Scope"}, {3, 1274, "4x Scope"}, {3, 1275, "8x Scope"},
    {3, 1280, "Iron sight"}, {3, 1281, "Green 4x Scope"}, {3, 2503, "2x Scope"},
    // Consumables (4)
    {4, 101, "Bandage"}, {4, 102, "Med Kit"}, {4, 103, "First Aid Kit"},
    {4, 104, "Greater Aid Kit"}, {4, 105, "Sports Drink"}, {4, 106, "Cardio Tonic"},
    {4, 107, "Sports Drink Lv 3"}, {4, 108, "Painkiller"}, {4, 111, "Rose"},
    {4, 115, "Sports Drink"}, {4, 117, "Greater Bandage"}, {4, 119, "Super Drink"},
    {4, 120, "Super Aid"}, {4, 121, "Super Serum"}, {4, 122, "Healer used on self"},
    {4, 306, "Tool kit"}, {4, 307, "Adv. Tool Kit"}, {4, 2504, "Med Kit"},
};

float DrawLootPage(ImDrawList* dl, UiModel& m, float x, float y, float w) {
    static int sLootCategory = 1; // 1=Guns, 2=Ammo, 3=Scopes, 4=Consumables

    const float controlH = kPanelPad * 2.f + kHeadingH + kToggleH + kSliderH + 42.f;
    SectionPanel(dl, x, y, w, controlH, "LOOT ESP");
    const float rx = x + kPanelPad, rw = w - 2.f * kPanelPad;
    float ry = y + kPanelPad + kHeadingH;
    ToggleLine(dl, "loot_esp", rx, ry, rw, kToggleH, "Show Selected Loot", &m.lootEsp);
    ry += kToggleH;
    if (!std::isfinite(m.espRange)) m.espRange = 600.f;
    m.espRange = std::clamp(m.espRange, 50.f, 600.f);
    char rangeText[24];
    std::snprintf(rangeText, sizeof rangeText, "%dm", static_cast<int>(m.espRange));
    SliderLine(dl, "loot_range", rx, ry, rw, kSliderH, "Loot Range", rangeText,
               &m.espRange, 50.f, 600.f, 10.f);
    ry += kSliderH;

    // Build merged category items: built-in v155 catalog + any extra discovered items.
    std::vector<Poseidon::LootCatalogItem> items;
    std::unordered_set<int> seenIds;
    for (const auto& entry : kBuiltinLootCatalog) {
        if (entry.kind == sLootCategory) {
            Poseidon::LootCatalogItem it;
            it.kind = entry.kind;
            it.propId = entry.propId;
            it.name = entry.name;
            items.push_back(std::move(it));
            seenIds.insert(entry.propId);
        }
    }
    const auto catalog = Poseidon::PythonBridge::Instance().GetLootCatalog();
    if (catalog) {
        for (const auto& item : catalog->items) {
            if (item.kind == sLootCategory && seenIds.find(item.propId) == seenIds.end()) {
                items.push_back(item);
                seenIds.insert(item.propId);
            }
        }
    }

    std::unordered_set<int> selected(m.selectedLootPropIds.begin(), m.selectedLootPropIds.end());
    char summary[96];
    std::snprintf(summary, sizeof summary, "%zu selected total", m.selectedLootPropIds.size());
    TextFit(dl, GetFonts().caption, ImVec2(rx + 5.f, ry + 9.f), col::TextDim,
            summary, rw - 178.f);
    if (ActionButton(dl, "##loot_all", rx + rw - 164.f, ry + 2.f, 80.f, 32.f, "Select All", false)) {
        for (const auto& it : items) {
            if (selected.insert(it.propId).second) {
                m.selectedLootPropIds.push_back(it.propId);
            }
        }
        std::sort(m.selectedLootPropIds.begin(), m.selectedLootPropIds.end());
    }
    if (ActionButton(dl, "##loot_clear", rx + rw - 78.f, ry + 2.f, 76.f, 32.f, "Clear", false)) {
        m.selectedLootPropIds.clear();
        selected.clear();
    }
    y += controlH + kGap;

    // Category picker bar (Guns / Ammo / Scopes / Consumables)
    const float catBarH = kPanelPad * 2.f + 36.f;
    SectionPanel(dl, x, y, w, catBarH, nullptr);
    const char* catLabels[] = {"Guns", "Ammo", "Scopes", "Consumables"};
    const float catGap = 8.f;
    const float btnW = (rw - catGap * 3.f) / 4.f;
    const float btnY = y + kPanelPad + 2.f;
    for (int idx = 0; idx < 4; ++idx) {
        char catId[32];
        std::snprintf(catId, sizeof catId, "##loot_cat_%d", idx + 1);
        const float bx = rx + static_cast<float>(idx) * (btnW + catGap);
        if (ActionButton(dl, catId, bx, btnY, btnW, 32.f, catLabels[idx], sLootCategory == idx + 1)) {
            sLootCategory = idx + 1;
        }
    }
    y += catBarH + kGap;

    const char* headings[] = {"GUNS", "AMMO", "SCOPES", "CONSUMABLES"};
    char headingBuf[48];
    std::snprintf(headingBuf, sizeof headingBuf, "%s (%zu)", headings[sLootCategory - 1], items.size());
    const float panelH = kPanelPad * 2.f + kHeadingH +
                         (items.empty() ? kToggleH : static_cast<float>(items.size()) * kToggleH);
    SectionPanel(dl, x, y, w, panelH, headingBuf);
    float rowY = y + kPanelPad + kHeadingH;
    if (items.empty()) {
        TextFit(dl, GetFonts().caption, ImVec2(rx + 6.f, rowY + 10.f),
                col::TextFaint, "No items in this category", rw - 12.f);
    } else {
        for (const auto& item : items) {
            bool checked = selected.find(item.propId) != selected.end();
            char id[40], label[96];
            std::snprintf(id, sizeof id, "loot_item_%d", item.propId);
            std::snprintf(label, sizeof label, "%s  #%d", item.name.c_str(), item.propId);
            if (ToggleLine(dl, id, rx, rowY, rw, kToggleH, label, &checked)) {
                if (checked) {
                    selected.insert(item.propId);
                    m.selectedLootPropIds.push_back(item.propId);
                    std::sort(m.selectedLootPropIds.begin(), m.selectedLootPropIds.end());
                } else {
                    selected.erase(item.propId);
                    auto& ids = m.selectedLootPropIds;
                    ids.erase(std::remove(ids.begin(), ids.end(), item.propId), ids.end());
                }
            }
            rowY += kToggleH;
        }
    }
    y += panelH + kGap;
    return y;
}

// ------------------------------------------------------------------------------------------
// Aimbot page (matches screenshot: AIM ASSIST + SILENT AIM left, AIM CONFIG + TARGETING right)

float SectionAimAssist(ImDrawList* dl, UiModel& m, float x, float y, float w) {
    const float h = kPanelPad * 2.f + kHeadingH + kToggleH * 2.f + kDropdownH;
    SectionPanel(dl, x, y, w, h, "AIM ASSIST");
    const float rx = x + kPanelPad, rw = w - kPanelPad * 2.f;
    float ry = y + kPanelPad + kHeadingH;
    ToggleLine(dl, "master_aim", rx, ry, rw, kToggleH, "Aim", &m.masterAim);
    ry += kToggleH;
    if (ToggleLine(dl, "aim_lock", rx, ry, rw, kToggleH, "Aim Lock", &m.aimLock) && m.aimLock) {
        m.masterAim = true;
    }
    ry += kToggleH;
    DropdownField(dl, "trigger_mode", rx, ry, rw, kDropdownH, "Trigger Mode", UiModel::kTriggerModes, kTriggerModeCount, &m.triggerMode);
    return y + h;
}

float SectionSilentAim(ImDrawList* dl, UiModel& m, float x, float y, float w) {
    const float h = kPanelPad * 2.f + kHeadingH + kToggleH * 3.f + (m.aimSilent360Target ? kDropdownH : 0.f) + kSliderH;
    SectionPanel(dl, x, y, w, h, "SILENT AIM");
    const float rx = x + kPanelPad, rw = w - kPanelPad * 2.f;
    float ry = y + kPanelPad + kHeadingH;
    if (ToggleLine(dl, "silent_aim", rx, ry, rw, kToggleH, "Silent Aim", &m.silentAim) && m.silentAim) {
        m.fovCircle = true;
        m.silent360 = false;
        m.aimSilent360Target = false;
        m.aimSilentTargetId = 0;
    }
    ry += kToggleH;
    if (ToggleLine(dl, "silent_360", rx, ry, rw, kToggleH, "360 Silent Aim", &m.silent360) && m.silent360) {
        m.silentAim = false;
        m.aimSilent360Target = false;
        m.aimSilentTargetId = 0;
    }
    ry += kToggleH;
    if (ToggleLine(dl, "silent_360_target", rx, ry, rw, kToggleH, "Aim Silent 360 Target", &m.aimSilent360Target)) {
        if (m.aimSilent360Target) {
            m.silentAim = false;
            m.silent360 = false;
        } else {
            m.aimSilentTargetId = 0;
        }
    }
    ry += kToggleH;
    if (m.aimSilent360Target) {
        static std::vector<std::string> sLabels;
        static std::vector<const char*> sLabelPtrs;
        static std::vector<int> sEntityIds;
        sLabels.clear();
        sLabelPtrs.clear();
        sEntityIds.clear();
        sLabels.push_back("Auto (Nearest)");
        sEntityIds.push_back(0);
        if (auto snap = Poseidon::PythonBridge::Instance().GetLatestSnapshot()) {
            for (const auto& e : snap->entities) {
                if (!e.isEnemy || e.entityId == 0) continue;
                char itemBuf[64];
                const char* nm = e.isBot ? "AI" : (e.name.empty() ? "Player" : e.name.c_str());
                std::snprintf(itemBuf, sizeof itemBuf, "%s (%.0fm)", nm, e.distance * 0.1f);
                sLabels.emplace_back(itemBuf);
                sEntityIds.push_back(e.entityId);
                if (sLabels.size() >= 32) break;
            }
        }
        int selIdx = 0;
        // Preserve a deliberate player lock when its entity leaves the snapshot.
        // Displaying Auto here used to conceal an active, unavailable target ID.
        if (m.aimSilentTargetId != 0 &&
            std::find(sEntityIds.begin(), sEntityIds.end(), m.aimSilentTargetId) == sEntityIds.end()) {
            char missing[64];
            std::snprintf(missing, sizeof missing, "Unavailable (ID %d)", m.aimSilentTargetId);
            sLabels.emplace_back(missing);
            sEntityIds.push_back(m.aimSilentTargetId);
        }
        for (size_t i = 0; i < sEntityIds.size(); ++i) {
            sLabelPtrs.push_back(sLabels[i].c_str());
            if (sEntityIds[i] == m.aimSilentTargetId) selIdx = static_cast<int>(i);
        }
        if (DropdownField(dl, "silent_target_player", rx, ry, rw, kDropdownH, "Target Player",
                          sLabelPtrs.data(), static_cast<int>(sLabelPtrs.size()), &selIdx)) {
            if (selIdx >= 0 && selIdx < static_cast<int>(sEntityIds.size())) {
                m.aimSilentTargetId = sEntityIds[selIdx];
            }
        }
        ry += kDropdownH;
    }
    char v[24];
    std::snprintf(v, sizeof v, "%dm", static_cast<int>(m.silentDistance));
    SliderLine(dl, "silent_distance", rx, ry, rw, kSliderH, "Silent Aim Distance", v, &m.silentDistance, 10.f, 500.f, 5.f);
    return y + h;
}

float SectionAimConfig(ImDrawList* dl, UiModel& m, float x, float y, float w) {
    const float h = kPanelPad * 2.f + kHeadingH + kSliderH * (m.aimLock ? 2.f : 3.f);
    SectionPanel(dl, x, y, w, h, "AIM CONFIG");
    const float rx = x + kPanelPad, rw = w - kPanelPad * 2.f;
    float ry = y + kPanelPad + kHeadingH;
    char v[24];
    std::snprintf(v, sizeof v, "%d px", static_cast<int>(m.fov));
    SliderLine(dl, "fov", rx, ry, rw, kSliderH, "FOV", v, &m.fov, 20.f, 500.f, 1.f);
    ry += kSliderH;
    std::snprintf(v, sizeof v, "%dm", static_cast<int>(m.aimRange));
    SliderLine(dl, "aim_range", rx, ry, rw, kSliderH, "Aim Range", v, &m.aimRange, 10.f, 1000.f, 1.f);
    if (!m.aimLock) {
        ry += kSliderH;
        std::snprintf(v, sizeof v, "%d%%", static_cast<int>(m.aimAssist));
        SliderLine(dl, "aim_assist", rx, ry, rw, kSliderH, "Aim Assist", v, &m.aimAssist, 10.f, 100.f, 1.f);
    }
    return y + h;
}

float SectionTargeting(ImDrawList* dl, UiModel& m, float x, float y, float w) {
    const float h = kPanelPad * 2.f + kHeadingH + kToggleH * 5.f + kDropdownH;
    SectionPanel(dl, x, y, w, h, "TARGETING");
    const float rx = x + kPanelPad, rw = w - kPanelPad * 2.f;
    float ry = y + kPanelPad + kHeadingH;
    ToggleLine(dl, "visible_check", rx, ry, rw, kToggleH, "Visible Check", &m.visibleCheck);
    ry += kToggleH;
    ToggleLine(dl, "ignore_knocked", rx, ry, rw, kToggleH, "Ignore Knocked", &m.ignoreKnocked);
    ry += kToggleH;
    ToggleLine(dl, "target_bots", rx, ry, rw, kToggleH, "Target Bots", &m.targetBots);
    ry += kToggleH;
    ToggleLine(dl, "fov_circle", rx, ry, rw, kToggleH, "FOV Circle", &m.fovCircle);
    ry += kToggleH;
    ToggleLine(dl, "aim_line", rx, ry, rw, kToggleH, "Aim Line", &m.aimLine);
    ry += kToggleH;
    DropdownField(dl, "target_bone", rx, ry, rw, kDropdownH, "Target Bone", UiModel::kTargetBones, kTargetBoneCount, &m.targetBone);
    return y + h;
}

float DrawAimbotPage(ImDrawList* dl, UiModel& m, float ox, float oy, float cw) {
    const bool two = cw >= kTwoColumnFrom;
    const float colW = two ? (cw - kGap) * 0.5f : cw;
    const float xr = ox + colW + kGap;

    float yl = SectionAimAssist(dl, m, ox, oy, colW) + kGap;
    yl = SectionSilentAim(dl, m, ox, yl, colW) + kGap;
    float yr = two ? oy : yl;
    yr = SectionAimConfig(dl, m, two ? xr : ox, yr, colW) + kGap;
    yr = SectionTargeting(dl, m, two ? xr : ox, yr, colW) + kGap;
    return std::max(yl, yr);
}

// ------------------------------------------------------------------------------------------
// Settings page

float SectionPreferences(ImDrawList* dl, UiModel& m, float x, float y, float w) {
    static const char* sCfgMsg = nullptr;
    static double sCfgMsgUntil = 0.0;
    const double now = ImGui::GetTime();
    const bool showMsg = (sCfgMsg != nullptr && now < sCfgMsgUntil);

    const float btnH = 36.f;
    const float msgH = showMsg ? (FontHeight(GetFonts().caption) + 6.f) : 0.f;
    const float h = kPanelPad * 2.f + kHeadingH + 3.f * kToggleH + 10.f + btnH + 4.f + msgH;
    SectionPanel(dl, x, y, w, h, "PREFERENCES");
    const float rx = x + kPanelPad, rw = w - kPanelPad * 2.f;
    float ry = y + kPanelPad + kHeadingH;
    ToggleLine(dl, "pref_hide_rec", rx, ry, rw, kToggleH, "Hide Overlay in Recordings", &m.hideInRecordings);
    ry += kToggleH;
    ToggleLine(dl, "pref_spectator_count", rx, ry, rw, kToggleH, "Spectator Counter", &m.espSpectatorCount);
    ry += kToggleH;
    ToggleLine(dl, "pref_fly_icon", rx, ry, rw, kToggleH, "Floating Fly Icon", &m.showFlyIcon);
    ry += kToggleH;
    RowDivider(dl, rx, ry, rw);
    ry += 10.f;

    const float halfW = (rw - 8.f) * 0.5f;
    if (ActionButton(dl, "##save_settings", rx, ry, halfW, btnH, "Save Settings", true)) {
        SaveUiPreferences(m);
        sCfgMsg = "Settings saved";
        sCfgMsgUntil = now + 2.5;
    }
    if (ActionButton(dl, "##load_settings", rx + halfW + 8.f, ry, halfW, btnH, "Load Settings", false)) {
        if (LoadUiPreferences(m)) {
            SyncConfig(m);
            sCfgMsg = "Settings loaded";
        } else {
            sCfgMsg = "No saved settings found";
        }
        sCfgMsgUntil = now + 2.5;
    }
    ry += btnH + 4.f;

    if (showMsg) {
        TextFit(dl, GetFonts().caption, ImVec2(rx + 4.f, ry), col::TextDim, sCfgMsg, rw - 8.f);
    }

    return y + h;
}

float SectionStatusLicense(ImDrawList* dl, float x, float y, float w) {
    static double sCopiedUntil = 0.0;
    const float h = kPanelPad * 2.f + kHeadingH + 148.f;
    SectionPanel(dl, x, y, w, h, "LICENSE & ENGINE");
    const float rx = x + kPanelPad + 4.f, rw = w - (kPanelPad + 4.f) * 2.f;
    float ry = y + kPanelPad + kHeadingH + 4.f;
    const Fonts& f = GetFonts();

    char expLine[128];
    std::snprintf(expLine, sizeof expLine, "Key Expires: %s", KeyAuth::GetRemainingTimeText());
    TextFit(dl, f.caption, ImVec2(rx, ry), col::Text, expLine, rw);
    ry += FontHeight(f.caption) + 6.f;

    char engLine[160];
    std::snprintf(engLine, sizeof engLine, "Engine: %s", Poseidon::PythonBridge::Instance().GetStatus().c_str());
    TextFit(dl, f.caption, ImVec2(rx, ry), col::TextDim, engLine, rw);
    ry += FontHeight(f.caption) + 12.f;

    if (ActionButton(dl, "##logout_key", rx, ry, rw, 36.f, "Change License Key", false)) {
        KeyAuth::Logout();
    }
    ry += 44.f;

    const char* errBtn = (ImGui::GetTime() < sCopiedUntil) ? "Copied & Saved!" : "Copy / Save Error Log";
    if (ActionButton(dl, "##export_err", rx, ry, rw, 36.f, errBtn, false)) {
        if (Poseidon::PythonBridge::Instance().ExportErrorLog()) {
            sCopiedUntil = ImGui::GetTime() + 2.5;
        }
    }
    return y + h;
}

float SectionDeviceSpoofer(ImDrawList* dl, float x, float y, float w) {
    static const char* sSpoofMsg = nullptr;
    static double sSpoofMsgUntil = 0.0;
    const double now = ImGui::GetTime();
    const bool showMsg = (sSpoofMsg != nullptr && now < sSpoofMsgUntil);

    const Fonts& f = GetFonts();
    const float btnH = 36.f;
    const float capH = FontHeight(f.caption);
    const float msgH = showMsg ? (capH + 6.f) : 0.f;
    const float h = kPanelPad * 2.f + kHeadingH + kToggleH + 10.f + btnH + 4.f + msgH;
    SectionPanel(dl, x, y, w, h, "FAKE DEVICE");

    const float rx = x + kPanelPad, rw = w - kPanelPad * 2.f;
    float ry = y + kPanelPad + kHeadingH;

    bool spoofOn = DeviceIdSpoofer::enabled_for_next_launch();
    if (ToggleLine(dl, "pref_hwid_spoof", rx, ry, rw, kToggleH, "Fake Device", &spoofOn)) {
        DeviceIdSpoofer::set_enabled_for_next_launch(spoofOn);
        if (spoofOn) {
            DeviceIdSpoofer::activate_now();
            sSpoofMsg = "Enabled";
        } else {
            sSpoofMsg = "Disabled (restart app)";
        }
        sSpoofMsgUntil = now + 3.0;
    }
    ry += kToggleH;
    RowDivider(dl, rx, ry, rw);
    ry += 10.f;

    if (ActionButton(dl, "##rotate_hwid", rx, ry, rw, btnH, "Generate New Device", true)) {
        DeviceIdSpoofer::set_enabled_for_next_launch(true);
        DeviceIdSpoofer::rotate_for_next_launch();
        DeviceIdSpoofer::clear_hariki_session();
        DeviceIdSpoofer::activate_now();
        sSpoofMsg = "Reset done - restart app";
        sSpoofMsgUntil = now + 4.0;
    }
    ry += btnH + 4.f;

    if (showMsg) {
        TextFit(dl, f.caption, ImVec2(rx + 4.f, ry), col::TextDim, sSpoofMsg, rw - 8.f);
    }

    return y + h;
}

float SectionBloodColor(ImDrawList* dl, UiModel& m, float x, float y, float w) {
    const float rx = x + kPanelPad, rw = w - kPanelPad * 2.f;
    const float h = kPanelPad * 2.f + kHeadingH + kDropdownH;
    SectionPanel(dl, x, y, w, h, "HIT EFFECT (3D)");
    const float ry = y + kPanelPad + kHeadingH;
    constexpr int kHitEffectCount = static_cast<int>(sizeof(UiModel::kHitEffectModes) / sizeof(UiModel::kHitEffectModes[0]));
    m.hitEffectMode = std::clamp(m.hitEffectMode, 0, kHitEffectCount - 1);
    DropdownField(dl, "hit_effect_mode", rx, ry, rw, kDropdownH, "Blood / Hit Effect",
                  UiModel::kHitEffectModes, kHitEffectCount, &m.hitEffectMode);
    return y + h;
}

float DrawSettingsPage(ImDrawList* dl, UiModel& m, float ox, float oy, float cw) {
    const bool two = cw >= kTwoColumnFrom;
    const float colW = two ? (cw - kGap) * 0.5f : cw;
    const float xr = ox + colW + kGap;

    float yl = SectionPreferences(dl, m, ox, oy, colW) + kGap;
    yl = SectionDeviceSpoofer(dl, ox, yl, colW) + kGap;
    float yr = two ? oy : yl;
    yr = SectionStatusLicense(dl, two ? xr : ox, yr, colW) + kGap;
    yr = SectionBloodColor(dl, m, two ? xr : ox, yr, colW) + kGap;
    return std::max(yl, yr);
}

int MapUiBoneToPayload(int uiBone) {
    switch (uiBone) {
        case 0: return 3; // Dynamic Crosshair
        case 1: return 0; // Head
        case 2: return 1; // Chest
        case 3: return 2; // Pelvis
        default: return 0;
    }
}

void SyncModelToCheatConfig(const UiModel& m) {
    auto& cfg = Poseidon::GetConfig();
    cfg.menuOpen = m.menuOpen;

    cfg.aimMaster          = m.masterAim;
    cfg.aimLock            = m.aimLock;
    cfg.aimTriggerMode     = m.triggerMode;
    cfg.aimSilent          = m.silentAim;
    cfg.aimSilent360       = m.silent360;
    cfg.aimSilent360Target = m.aimSilent360Target;
    cfg.aimSilentTargetId  = m.aimSilent360Target ? m.aimSilentTargetId : 0;
    cfg.aimSilentDistance  = m.silentDistance;
    cfg.aimFovRadius       = m.fov;
    cfg.aimDistance        = m.aimRange;
    cfg.aimSmoothness      = 1.0f;
    cfg.aimPower           = std::clamp(m.aimAssist / 100.0f, 0.10f, 1.0f);
    cfg.aimVisibleCheck    = m.visibleCheck;
    cfg.aimIgnoreKnocked   = m.ignoreKnocked;
    cfg.aimShowFovCircle   = m.fovCircle;
    cfg.aimShowLine        = m.aimLine;
    cfg.aimBoneMode        = MapUiBoneToPayload(m.targetBone);

    cfg.espMaster     = m.espMaster;
    cfg.espLines      = m.espLines;
    cfg.espShowBox    = m.espShowBox;
    cfg.espSkeleton   = m.espSkeleton;
    cfg.espHealthBar  = m.espHealthBar;
    cfg.espPlayerName = m.espPlayerName;
    cfg.espDistance   = m.espDistance;
    cfg.espEdgeArrows = m.espEdgeArrows;
    cfg.espEnemyCount = m.espEnemyCount;
    cfg.espXRay       = m.espXRay;
    cfg.lootEsp       = m.lootEsp;
    cfg.selectedLootPropIds = m.selectedLootPropIds;
    Poseidon::PythonBridge::Instance().SetLootSelection(m.selectedLootPropIds);
    cfg.enemyModelScale = m.enemyModelScale;
    cfg.playerModelScale = m.playerModelScale;
    cfg.enemyModelScaleEnabled = m.enemyModelScaleEnabled;
    cfg.playerModelScaleEnabled = m.playerModelScaleEnabled;
    cfg.gunScale = m.gunScale;
    cfg.gunScaleEnabled = m.gunScaleEnabled;
    cfg.freezeThrownBombs = m.freezeThrownBombs;
    cfg.noGrass = m.noGrass;
    cfg.speedHackEnabled = m.speedHackEnabled;
    cfg.speedHackScale = m.speedHackScale;
    cfg.wallWalkEnabled = m.wallWalkEnabled;
    cfg.noFallDamageEnabled = m.noFallDamageEnabled;
    cfg.flyEnabled = m.flyEnabled;
    cfg.flySpeed = m.flySpeed;
    cfg.flyVerticalSpeed = m.flyVerticalSpeed;
    cfg.flyVertical = m.flyEnabled ? m.flyVertical : 0.0f;
    {
        constexpr int kHitEffectIdCount = static_cast<int>(sizeof(UiModel::kHitEffectIds) / sizeof(UiModel::kHitEffectIds[0]));
        const int idx = std::clamp(m.hitEffectMode, 0, kHitEffectIdCount - 1);
        cfg.hitEffectMode = UiModel::kHitEffectIds[idx];
    }
    cfg.espBoxStyle   = m.espBoxStyle;
    cfg.espLineOrigin = m.espLineOrigin;
    cfg.espLineHeight = m.espLineHeight;
    cfg.espRange      = m.espRange;
    cfg.espHideBots   = m.espHideBots || !m.targetBots;

    cfg.settingsCrosshair        = false;
    cfg.settingsHideInRecordings = m.hideInRecordings;
}

}  // namespace

void SyncConfig(const UiModel& model) {
    SyncModelToCheatConfig(model);
}

void Draw(UiModel& model, LogBuffer& /*log*/) {
    FrameContext& fc = Frame();
    fc.out = FrameOutput{};

    ImGuiIO& io = ImGui::GetIO();
    model.PushFrameMs(io.DeltaTime * 1000.f);
    ApplyQuality(fc.in.lowQuality);

    const ImVec2 display = io.DisplaySize;
    const Insets& sa = fc.in.safeArea;

    // Responsive floating window sized for both iPhone (portrait/landscape) and iPad
    const float availW = std::max(display.x - sa.left - sa.right - 20.f, 280.f);
    const float availH = std::max(display.y - sa.top - sa.bottom - 20.f, 220.f);
    const float winW = std::min(availW, 920.f);
    const float winH = std::min(availH, 600.f);
    const float wx = sa.left + (display.x - sa.left - sa.right - winW) * 0.5f;
    const float wy = sa.top  + (display.y - sa.top - sa.bottom - winH) * 0.5f;

    const bool wide = winW >= kWideFrom;
    const float sideW = wide ? kSidebarWide : kSidebarRail;
    const float bodyTop = wy + kTitleBarH;
    const float bodyH = std::max(winH - kTitleBarH - kStatusBarH, 100.f);
    const float contentX = wx + sideW + 12.f;
    const float contentW = std::max(winW - sideW - 24.f, 160.f);
    const bool authorized = KeyAuth::IsAuthorized();

    // Subtle dim behind floating window
    ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0.f, 0.f), display, IM_COL32(0, 0, 0, 80));

    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus |
                                   ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoScrollWithMouse |
                                   ImGuiWindowFlags_NoBackground;

    if (!authorized) {
        const float cardW = std::min(availW, 420.f);
        const float cardH = 252.f;
        const float lx = sa.left + (display.x - sa.left - sa.right - cardW) * 0.5f;
        const float ly = sa.top  + (display.y - sa.top - sa.bottom - cardH) * 0.5f;

        ImGui::SetNextWindowPos(ImVec2(lx, ly));
        ImGui::SetNextWindowSize(ImVec2(cardW, cardH));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, kWinRounding);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
        ImGui::Begin("##poseidon_lic", nullptr, flags);
        ImGui::PopStyleVar(3);

        ImDrawList* dl = ImGui::GetWindowDrawList();
        DrawLicensePage(dl, lx, ly, cardW);

        // Compact top-right close button on the license frame
        {
            const float r = 11.f;
            const ImVec2 c(lx + cardW - 20.f, ly + 20.f);
            ImGui::SetCursorScreenPos(ImVec2(c.x - r - 4.f, c.y - r - 4.f));
            if (ImGui::InvisibleButton("##close_lic", ImVec2((r + 4.f) * 2.f, (r + 4.f) * 2.f))) {
                model.menuOpen = false;
            }
            const bool held = ImGui::IsItemActive();
            dl->AddCircleFilled(c, r, held ? col::RowHeld : col::Row, 20);
            dl->AddLine(ImVec2(c.x - 4.f, c.y - 4.f), ImVec2(c.x + 4.f, c.y + 4.f), col::TextDim, 1.4f);
            dl->AddLine(ImVec2(c.x + 4.f, c.y - 4.f), ImVec2(c.x - 4.f, c.y + 4.f), col::TextDim, 1.4f);
        }

        ImGui::End();
        SyncModelToCheatConfig(model);
        return;
    }

    ImGui::SetNextWindowPos(ImVec2(wx, wy));
    ImGui::SetNextWindowSize(ImVec2(winW, winH));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, kWinRounding);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
    ImGui::Begin("##poseidon_win", nullptr, flags);
    ImGui::PopStyleVar(3);

    ImDrawList* dl = ImGui::GetWindowDrawList();
    const Fonts& f = GetFonts();

    // Main macOS window chrome
    dl->AddRectFilled(ImVec2(wx, wy), ImVec2(wx + winW, wy + winH), col::WindowBg, kWinRounding);
    dl->AddRect(ImVec2(wx, wy), ImVec2(wx + winW, wy + winH), col::WindowBorder, kWinRounding, 0, 1.f);

    // Titlebar: traffic-light dots + title + close button
    const float dotY = wy + kTitleBarH * 0.5f;
    dl->AddCircleFilled(ImVec2(wx + 18.f, dotY), 5.5f, col::DotRed, 16);
    dl->AddCircleFilled(ImVec2(wx + 35.f, dotY), 5.5f, col::DotYellow, 16);
    dl->AddCircleFilled(ImVec2(wx + 52.f, dotY), 5.5f, col::DotGreen, 16);
    TextFit(dl, f.caption, ImVec2(wx + 70.f, dotY - FontHeight(f.caption) * 0.5f),
            col::TextDim, kWindowTitle, winW - 120.f);

    // Top-right circular X close button
    {
        const float r = 13.f;
        const ImVec2 c(wx + winW - 22.f, dotY);
        ImGui::SetCursorScreenPos(ImVec2(c.x - r - 4.f, c.y - r - 4.f));
        if (ImGui::InvisibleButton("##close_win", ImVec2((r + 4.f) * 2.f, (r + 4.f) * 2.f))) {
            model.menuOpen = false;
            SaveUiPreferences(model);
        }
        const bool held = ImGui::IsItemActive();
        dl->AddCircleFilled(c, r, held ? col::RowHeld : col::Row, 20);
        dl->AddLine(ImVec2(c.x - 4.5f, c.y - 4.5f), ImVec2(c.x + 4.5f, c.y + 4.5f), col::TextDim, 1.5f);
        dl->AddLine(ImVec2(c.x + 4.5f, c.y - 4.5f), ImVec2(c.x - 4.5f, c.y + 4.5f), col::TextDim, 1.5f);
    }

    dl->AddLine(ImVec2(wx, bodyTop), ImVec2(wx + winW, bodyTop), col::Divider, 1.f);

    // Sidebar
    DrawSidebar(dl, model, wx, bodyTop, sideW, bodyH, wide, authorized);

    // Scrollable body
    ImGui::SetCursorScreenPos(ImVec2(contentX, bodyTop + 10.f));
    ImGui::BeginChild("##content", ImVec2(contentW, bodyH - 18.f), ImGuiChildFlags_None, ImGuiWindowFlags_NoScrollbar);

    const float dy = fc.in.scrollDeltaY;
    if (dy != 0.f) ImGui::SetScrollY(ImGui::GetScrollY() - dy);

    ImDrawList* cdl = ImGui::GetWindowDrawList();
    const ImVec2 origin = ImGui::GetCursorScreenPos();
    const float ox = origin.x + 1.f, cw = contentW - 2.f;

    float endY = origin.y;
    if (!authorized) {
        endY = DrawLicensePage(cdl, ox, origin.y, cw);
    } else {
        switch (model.tab) {
            case Tab::Esp:      endY = DrawEspPage(cdl, model, ox, origin.y, cw); break;
            case Tab::Aimbot:   endY = DrawAimbotPage(cdl, model, ox, origin.y, cw); break;
            case Tab::Memory:   endY = DrawMemoryPage(cdl, model, ox, origin.y, cw); break;
            case Tab::Loot:     endY = DrawLootPage(cdl, model, ox, origin.y, cw); break;
            case Tab::Settings: endY = DrawSettingsPage(cdl, model, ox, origin.y, cw); break;
        }
    }

    ImGui::SetCursorScreenPos(ImVec2(origin.x, std::max(endY - 1.f, origin.y)));
    ImGui::Dummy(ImVec2(1.f, 1.f));

    fc.out.atTop    = ImGui::GetScrollY() <= 0.5f;
    fc.out.atBottom = ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 0.5f;
    ImGui::EndChild();

    // Bottom status bar (● READY ... FPS)
    const float statusY = wy + winH - kStatusBarH;
    dl->AddLine(ImVec2(wx, statusY), ImVec2(wx + winW, statusY), col::Divider, 1.f);
    const float sy = statusY + kStatusBarH * 0.5f;
    dl->AddCircleFilled(ImVec2(wx + 16.f, sy), 3.5f, authorized ? col::DotGreen : col::DotYellow, 12);
    TextAt(dl, f.caption, ImVec2(wx + 26.f, sy - FontHeight(f.caption) * 0.5f),
           col::TextFaint, authorized ? "READY" : "LICENSE REQUIRED");

    char fpsBuf[32];
    std::snprintf(fpsBuf, sizeof fpsBuf, "%.1f FPS", io.Framerate);
    const float fpsW = TextWidth(f.caption, fpsBuf);
    TextAt(dl, f.caption, ImVec2(wx + winW - 24.f - fpsW, sy - FontHeight(f.caption) * 0.5f), col::TextFaint, fpsBuf);

    // Subtle corner grip lines
    dl->AddLine(ImVec2(wx + winW - 14.f, wy + winH - 5.f), ImVec2(wx + winW - 5.f, wy + winH - 14.f), col::Divider, 1.f);
    dl->AddLine(ImVec2(wx + winW - 9.f, wy + winH - 5.f), ImVec2(wx + winW - 5.f, wy + winH - 9.f), col::Divider, 1.f);

    ImGui::End();

    SyncModelToCheatConfig(model);
}

}  // namespace ui
