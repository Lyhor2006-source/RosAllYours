#include "ESPRenderer.h"
#include "PythonBridge.h"
#include "imgui.h"
#include "ui/Theme.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace Poseidon {

static constexpr ImU32 kColEnemyVis     = IM_COL32(255, 72, 72, 255);
static constexpr ImU32 kColEnemyHidden  = IM_COL32(255, 190, 50, 255);
static constexpr ImU32 kColBot          = IM_COL32(90, 200, 255, 255);
static constexpr ImU32 kColKnocked      = IM_COL32(180, 180, 180, 220);
static constexpr ImU32 kColEspPurple    = IM_COL32(175, 96, 255, 255);
static constexpr ImU32 kColAimLine      = IM_COL32(48, 245, 92, 255);
static constexpr ImU32 kColAimOutline   = IM_COL32(0, 0, 0, 185);
static constexpr ImU32 kColFov          = IM_COL32(255, 255, 255, 200);
static constexpr ImU32 kColCrosshair    = IM_COL32(255, 0, 0, 255);
static constexpr ImU32 kColLootGun      = IM_COL32(255, 210, 95, 235);
static constexpr ImU32 kColLootAmmo     = IM_COL32(115, 205, 255, 235);
static constexpr ImU32 kColLootScope    = IM_COL32(184, 143, 255, 235);
static constexpr ImU32 kColLootHealer   = IM_COL32(82, 235, 145, 235);

void RenderLootOverlay(ImDrawList* drawList, const LootSnapshot& snap,
                       const CheatConfig& cfg) {
    if (!drawList || !cfg.lootEsp || cfg.selectedLootPropIds.empty()) return;
    const size_t count = std::min<size_t>(snap.items.size(), 48);
    for (size_t i = 0; i < count; ++i) {
        const LootItem& item = snap.items[i];
        if (!std::binary_search(cfg.selectedLootPropIds.begin(),
                                cfg.selectedLootPropIds.end(), item.propId)) continue;
        if (item.distance > cfg.espRange) continue;
        const char* kind = item.kind == 1 ? "Gun" : item.kind == 2 ? "Ammo" :
                           item.kind == 3 ? "Scope" : "Healer";
        const ImU32 color = item.kind == 1 ? kColLootGun :
                            item.kind == 2 ? kColLootAmmo :
                            item.kind == 3 ? kColLootScope : kColLootHealer;
        char fallback[40], distance[24];
        std::snprintf(fallback, sizeof fallback, "%s #%d", kind, item.propId);
        std::snprintf(distance, sizeof distance, "%.0fm", item.distance);
        const char* name = item.name.empty() ? fallback : item.name.c_str();
        ImFont* font = ui::GetFonts().esp ? ui::GetFonts().esp : ImGui::GetFont();
        ImGui::PushFont(font);
        const float size = ImGui::GetFontSize();
        const ImVec2 nameSize = ImGui::CalcTextSize(name);
        const ImVec2 distanceSize = ImGui::CalcTextSize(distance);
        const float height = std::max(nameSize.y, distanceSize.y) + 5.0f;
        const float width = nameSize.x + distanceSize.x + 18.0f;
        const float left = item.x - width * 0.5f;
        const float top = item.y - height - 5.0f;
        drawList->AddRectFilled(ImVec2(left, top), ImVec2(left + width, top + height),
                                IM_COL32(14, 15, 20, 205), 4.5f);
        drawList->AddRect(ImVec2(left, top), ImVec2(left + width, top + height),
                          IM_COL32(255, 255, 255, 28), 4.5f, 0, 0.8f);
        drawList->AddRectFilled(ImVec2(left + 4.0f, top + 2.0f),
                                ImVec2(left + 6.0f, top + height - 2.0f), color, 1.0f);
        drawList->AddText(font, size, ImVec2(left + 9.0f, top + 2.5f),
                          IM_COL32(244, 246, 250, 255), name);
        drawList->AddText(font, size, ImVec2(left + 12.0f + nameSize.x, top + 2.5f),
                          color, distance);
        ImGui::PopFont();
    }
}

static ImU32 TeamAccentColor(int teamId, bool isBot, bool isKnocked) {
    if (isKnocked) return kColKnocked;
    if (isBot) return kColBot;
    static constexpr ImU32 kPalette[] = {
        IM_COL32(168, 128, 255, 255), // violet
        IM_COL32(255, 92, 108, 255),  // coral red
        IM_COL32(96, 188, 255, 255),  // sky blue
        IM_COL32(255, 178, 72, 255),  // amber
        IM_COL32(92, 232, 168, 255),  // mint
        IM_COL32(255, 118, 214, 255), // pink
        IM_COL32(154, 226, 86, 255),  // lime
        IM_COL32(255, 134, 88, 255),  // tangerine
    };
    const unsigned idx = static_cast<unsigned>(teamId < 0 ? -teamId : teamId) % (sizeof(kPalette) / sizeof(kPalette[0]));
    return kPalette[idx];
}

static constexpr int kSkelPairs[][2] = {
    {0, 1}, {1, 2}, {2, 3},         // head -> neck -> chest -> pelvis
    {1, 4}, {4, 5}, {5, 6},         // neck -> L shoulder -> L elbow -> L hand
    {1, 7}, {7, 8}, {8, 9},         // neck -> R shoulder -> R elbow -> R hand
    {3, 10}, {10, 11}, {11, 12},    // pelvis -> L hip -> L knee -> L foot
    {3, 13}, {13, 14}, {14, 15},    // pelvis -> R hip -> R knee -> R foot
};

static void DrawCornerBox(ImDrawList* dl, float x, float y, float w, float h, ImU32 col, float thickness) {
    const float cx = w * 0.25f;
    const float cy = h * 0.25f;
    dl->AddLine(ImVec2(x, y), ImVec2(x + cx, y), col, thickness);
    dl->AddLine(ImVec2(x, y), ImVec2(x, y + cy), col, thickness);
    dl->AddLine(ImVec2(x + w, y), ImVec2(x + w - cx, y), col, thickness);
    dl->AddLine(ImVec2(x + w, y), ImVec2(x + w, y + cy), col, thickness);
    dl->AddLine(ImVec2(x, y + h), ImVec2(x + cx, y + h), col, thickness);
    dl->AddLine(ImVec2(x, y + h), ImVec2(x, y + h - cy), col, thickness);
    dl->AddLine(ImVec2(x + w, y + h), ImVec2(x + w - cx, y + h), col, thickness);
    dl->AddLine(ImVec2(x + w, y + h), ImVec2(x + w, y + h - cy), col, thickness);
}

void RenderScreenCrosshair(float screenW, float screenH, ImDrawList* drawList) {
    if (!drawList) return;
    const float cx = screenW * 0.5f;
    const float cy = screenH * 0.5f;
    drawList->AddLine(ImVec2(cx - 7.0f, cy), ImVec2(cx + 7.0f, cy), kColCrosshair, 1.5f);
    drawList->AddLine(ImVec2(cx, cy - 7.0f), ImVec2(cx, cy + 7.0f), kColCrosshair, 1.5f);
}

void RenderFOVCircle(float centerX, float centerY, ImDrawList* drawList, const CheatConfig& cfg) {
    if (!drawList || !cfg.aimShowFovCircle) return;
    if (!cfg.aimMaster && !cfg.aimSilent && !cfg.aimSilent360) return;
    drawList->AddCircle(ImVec2(centerX, centerY), cfg.aimFovRadius, kColFov, 72, 1.2f);
}

void RenderESPOverlay(float screenW, float screenH, ImDrawList* drawList,
                      const EspSnapshot& snap, const CheatConfig& cfg) {
    if (!drawList || screenW <= 0.0f || screenH <= 0.0f) return;

    const float cx = screenW * 0.5f;
    const float cy = screenH * 0.5f;
    float bestAimDist = cfg.aimFovRadius;
    ImVec2 bestAimPt(0.0f, 0.0f);
    bool hasAimTarget = false;

    if (cfg.espMaster || cfg.aimShowLine) {
        int enemyCount = 0;
        int botCount = 0;

        ImVec2 lineStart(cx, 0.0f);
        switch (static_cast<LineOrigin>(cfg.espLineOrigin)) {
            case LineOrigin::Top:         lineStart = ImVec2(cx, 0.0f); break;
            case LineOrigin::Crosshair:   lineStart = ImVec2(cx, cy); break;
            case LineOrigin::Bottom:      lineStart = ImVec2(cx, screenH); break;
            case LineOrigin::FloatingBar: lineStart = ImVec2(cx, std::clamp(cfg.espLineHeight, 20.0f, screenH - 20.0f)); break;
        }

        for (const auto& e : snap.entities) {
            if (!e.isEnemy) continue;
            if (cfg.espHideBots && e.isBot) continue;
            if (cfg.espRange > 0.0f && (e.distance * 0.1f) > cfg.espRange) continue;

            if (e.isBot) botCount++;
            else enemyCount++;

            if (cfg.aimShowLine && e.onScreen && (cfg.aimMaster || cfg.aimSilent || cfg.aimSilent360)) {
                if ((!cfg.aimIgnoreKnocked || !e.isKnocked) && (!cfg.aimVisibleCheck || e.isVisible)) {
                    auto evalBone = [&](float fr, ImVec2& pt) -> float {
                        pt = ImVec2(e.headX + fr * (e.footX - e.headX),
                                    e.headY + fr * (e.footY - e.headY));
                        const float dx = pt.x - cx;
                        const float dy = pt.y - cy;
                        return std::sqrt(dx * dx + dy * dy);
                    };
                    ImVec2 candPt(e.headX, e.headY);
                    float d = FLT_MAX;
                    if (cfg.aimBoneMode == 3) {
                        for (float fr : {0.0f, 0.30f, 0.55f}) {
                            ImVec2 pt;
                            const float bd = evalBone(fr, pt);
                            if (bd < d) {
                                d = bd;
                                candPt = pt;
                            }
                        }
                    } else {
                        const float fr = (cfg.aimBoneMode == 0) ? 0.0f : (cfg.aimBoneMode == 1 ? 0.30f : 0.55f);
                        d = evalBone(fr, candPt);
                    }
                    if (d <= bestAimDist) {
                        bestAimDist = d;
                        bestAimPt = candPt;
                        hasAimTarget = true;
                    }
                }
            }

            if (!cfg.espMaster) continue;

            ImU32 col = e.isKnocked ? kColKnocked
                      : e.isBot     ? kColBot
                      : e.isVisible ? kColEnemyVis
                                    : kColEnemyHidden;

            if (!e.onScreen) {
                if (cfg.espEdgeArrows) {
                    const float s = std::sin(e.offscreenAngleRad);
                    const float c = std::cos(e.offscreenAngleRad);
                    const float rx = screenW * 0.42f;
                    const float ry = screenH * 0.42f;
                    ImVec2 tip(cx + s * rx, cy - c * ry);
                    const float ang = std::atan2(tip.y - cy, tip.x - cx);
                    ImVec2 p1(tip.x - std::cos(ang - 0.45f) * 14.0f,
                              tip.y - std::sin(ang - 0.45f) * 14.0f);
                    ImVec2 p2(tip.x - std::cos(ang + 0.45f) * 14.0f,
                              tip.y - std::sin(ang + 0.45f) * 14.0f);
                    drawList->AddTriangleFilled(tip, p1, p2, col);
                }
                continue;
            }

            float boxH = std::max(14.0f, std::fabs(e.footY - e.headY));
            float boxW = boxH * 0.55f;
            float centerX = (e.headX + e.footX) * 0.5f;
            float boxX = centerX - boxW * 0.5f;
            float boxY = std::min(e.headY, e.footY);

            if (cfg.espLines) {
                drawList->AddLine(lineStart, ImVec2(centerX, boxY), kColEspPurple, 1.0f);
            }

            if (cfg.espShowBox) {
                const ImU32 boxCol = kColEspPurple;
                if (cfg.espBoxStyle == static_cast<int>(BoxStyle::CornerBox)) {
                    DrawCornerBox(drawList, boxX, boxY, boxW, boxH, IM_COL32(0, 0, 0, 165), 2.2f);
                    DrawCornerBox(drawList, boxX, boxY, boxW, boxH, boxCol, 1.2f);
                } else {
                    drawList->AddRect(ImVec2(boxX, boxY), ImVec2(boxX + boxW, boxY + boxH), IM_COL32(0, 0, 0, 165), 4.0f, 0, 2.2f);
                    drawList->AddRect(ImVec2(boxX, boxY), ImVec2(boxX + boxW, boxY + boxH), boxCol, 4.0f, 0, 1.2f);
                }
            }

            if (cfg.espSkeleton && e.bones.size() >= 16) {
                const float skelScale = std::clamp(boxH / 110.0f, 0.55f, 1.0f);
                const float coreW = 1.15f * skelScale;
                const float outW = coreW + 1.15f;
                const ImU32 skelOut = IM_COL32(0, 0, 0, 165);
                const ImU32 skelCore = IM_COL32(255, 255, 255, 250);

                // Two-pass draw so joints connect smoothly without dark outline notches
                for (const auto& pair : kSkelPairs) {
                    const auto& a = e.bones[pair[0]];
                    const auto& b = e.bones[pair[1]];
                    if (a.valid && b.valid) {
                        drawList->AddLine(ImVec2(a.x, a.y), ImVec2(b.x, b.y), skelOut, outW);
                    }
                }
                if (e.bones[0].valid) {
                    const float headR = std::clamp(boxH * 0.085f, 2.2f, 7.5f);
                    drawList->AddCircle(ImVec2(e.bones[0].x, e.bones[0].y), headR, skelOut, 24, outW);
                }
                for (const auto& pair : kSkelPairs) {
                    const auto& a = e.bones[pair[0]];
                    const auto& b = e.bones[pair[1]];
                    if (a.valid && b.valid) {
                        drawList->AddLine(ImVec2(a.x, a.y), ImVec2(b.x, b.y), skelCore, coreW);
                    }
                }
                if (e.bones[0].valid) {
                    const float headR = std::clamp(boxH * 0.085f, 2.2f, 7.5f);
                    drawList->AddCircle(ImVec2(e.bones[0].x, e.bones[0].y), headR, skelCore, 24, coreW);
                }
            }

            if (cfg.espHealthBar && e.maxHp > 0) {
                float frac = std::clamp(static_cast<float>(e.hp) / static_cast<float>(e.maxHp), 0.0f, 1.0f);
                float barX = boxX - 6.0f;
                drawList->AddRectFilled(ImVec2(barX, boxY), ImVec2(barX + 3.0f, boxY + boxH), IM_COL32(0, 0, 0, 160));
                ImU32 hpCol = IM_COL32(static_cast<int>((1.0f - frac) * 255),
                                       static_cast<int>(frac * 255), 40, 255);
                drawList->AddRectFilled(ImVec2(barX, boxY + boxH * (1.0f - frac)),
                                        ImVec2(barX + 3.0f, boxY + boxH), hpCol);
            }

            if (cfg.espPlayerName || cfg.espDistance) {
                const float meters = e.distance * 0.1f;
                const char* rawName = e.isBot ? "AI" : (e.name.empty() ? "Enemy" : e.name.c_str());
                const size_t rawLen = e.isBot ? 2 : (e.name.empty() ? 5 : e.name.size());
                char shortName[24];
                const char* displayName = rawName;
                if (rawLen > 14) {
                    size_t cut = 0;
                    int chars = 0;
                    while (cut < rawLen && chars < 12) {
                        const unsigned char ch = static_cast<unsigned char>(rawName[cut]);
                        const size_t step = (ch >= 0xF0) ? 4 : (ch >= 0xE0) ? 3 : (ch >= 0xC0) ? 2 : 1;
                        if (cut + step > sizeof(shortName) - 3) break;
                        cut += step;
                        ++chars;
                    }
                    std::memcpy(shortName, rawName, cut);
                    shortName[cut] = '.';
                    shortName[cut + 1] = '.';
                    shortName[cut + 2] = '\0';
                    displayName = shortName;
                }
                char distBuf[24];
                std::snprintf(distBuf, sizeof(distBuf), "%.0fm", meters);

                ImFont* espFont = ui::GetFonts().esp ? ui::GetFonts().esp : ImGui::GetFont();
                ImGui::PushFont(espFont);
                const float fontSize = ImGui::GetFontSize();

                const ImU32 accent = TeamAccentColor(e.teamId, e.isBot, e.isKnocked);
                const ImVec2 nameSz = cfg.espPlayerName ? ImGui::CalcTextSize(displayName) : ImVec2(0.0f, 0.0f);
                const ImVec2 distSz = cfg.espDistance ? ImGui::CalcTextSize(distBuf) : ImVec2(0.0f, 0.0f);
                const float textH = std::max(nameSz.y, distSz.y);
                const float gap = (cfg.espPlayerName && cfg.espDistance) ? 4.5f : 0.0f;
                const float barW = 2.0f;
                const float barGap = 4.0f;
                const float padX = 4.5f;
                const float padY = 2.0f;
                const float pillW = padX + barW + barGap + nameSz.x + gap + distSz.x + padX;
                const float pillH = textH + padY * 2.0f;
                const float px = centerX - pillW * 0.5f;
                const float py = boxY - pillH - 3.5f;

                drawList->AddRectFilled(ImVec2(px, py), ImVec2(px + pillW, py + pillH), IM_COL32(14, 15, 20, 205), 4.5f);
                drawList->AddRect(ImVec2(px, py), ImVec2(px + pillW, py + pillH), IM_COL32(255, 255, 255, 28), 4.5f, 0, 0.8f);

                // Left team-colored accent bar
                drawList->AddRectFilled(ImVec2(px + padX, py + padY + 0.5f),
                                        ImVec2(px + padX + barW, py + pillH - padY - 0.5f),
                                        accent, 1.0f);

                float tx = px + padX + barW + barGap;
                const float ty = py + (pillH - textH) * 0.5f;
                if (cfg.espPlayerName) {
                    drawList->AddText(espFont, fontSize, ImVec2(tx, ty), IM_COL32(244, 246, 250, 255), displayName);
                    tx += nameSz.x + gap;
                }
                if (cfg.espDistance) {
                    drawList->AddText(espFont, fontSize, ImVec2(tx, ty), accent, distBuf);
                }
                ImGui::PopFont();
            }
        }

        if (cfg.espMaster && cfg.espEnemyCount && (enemyCount > 0 || botCount > 0)) {
            char countBuf[64];
            std::snprintf(countBuf, sizeof(countBuf), "ENEMIES: %d  |  AI: %d", enemyCount, botCount);
            ImFont* hudFont = ui::GetFonts().label ? ui::GetFonts().label : ImGui::GetFont();
            ImGui::PushFont(hudFont);
            const float hudSize = ImGui::GetFontSize();
            ImVec2 ts = ImGui::CalcTextSize(countBuf);
            float padX = 10.0f, padY = 4.0f;
            float x0 = (screenW - ts.x) * 0.5f - padX;
            float y0 = 18.0f;
            drawList->AddRectFilled(ImVec2(x0, y0), ImVec2(x0 + ts.x + padX * 2, y0 + ts.y + padY * 2),
                                    IM_COL32(15, 20, 30, 185), 6.0f);
            drawList->AddText(hudFont, hudSize, ImVec2(x0 + padX, y0 + padY), IM_COL32(255, 95, 95, 255), countBuf);
            ImGui::PopFont();
        }


    }

    if (cfg.aimShowLine && hasAimTarget) {
        drawList->AddLine(ImVec2(cx, cy), bestAimPt, kColAimOutline, 3.8f);
        drawList->AddLine(ImVec2(cx, cy), bestAimPt, kColAimLine, 2.0f);
        drawList->AddCircleFilled(ImVec2(cx, cy), 5.0f, kColAimLine, 16);
        drawList->AddCircle(bestAimPt, 5.5f, kColAimOutline, 16, 3.2f);
        drawList->AddCircle(bestAimPt, 5.5f, kColAimLine, 16, 1.8f);
    }

    if (cfg.settingsCrosshair) {
        RenderScreenCrosshair(screenW, screenH, drawList);
    }

    RenderFOVCircle(cx, cy, drawList, cfg);
}

} // namespace Poseidon
