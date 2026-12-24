#pragma once

#include "CheatConfig.h"

struct ImDrawList;

namespace Poseidon {

void RenderESPOverlay(float screenW, float screenH, ImDrawList* drawList,
                      const EspSnapshot& snap, const CheatConfig& cfg);

void RenderLootOverlay(ImDrawList* drawList, const LootSnapshot& snap,
                       const CheatConfig& cfg);

void RenderFOVCircle(float centerX, float centerY, ImDrawList* drawList,
                     const CheatConfig& cfg);

void RenderScreenCrosshair(float screenW, float screenH, ImDrawList* drawList);

} // namespace Poseidon
