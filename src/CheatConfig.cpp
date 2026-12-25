#include "CheatConfig.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>

namespace Poseidon {

std::string CheatConfig::serializeAimCfg(float screenW, float screenH, float scaleX, float scaleY, double nowEpochSec) const {
    const float fbW = screenW * std::max(scaleX, 1.0f);
    const float fbH = screenH * std::max(scaleY, 1.0f);

    double c[100] = {0.0};
    c[0]  = aimMaster ? 1.0 : 0.0;
    c[1]  = static_cast<double>(aimTriggerMode);
    c[2]  = static_cast<double>(aimFovRadius);
    c[3]  = aimLock ? 0.0 : static_cast<double>(aimSmoothness);
    c[4]  = aimLock ? 1.0 : static_cast<double>(aimPower);
    c[5]  = aimVisibleCheck ? 1.0 : 0.0;
    c[6]  = aimIgnoreKnocked ? 1.0 : 0.0;
    c[7]  = static_cast<double>(aimBoneMode);
    c[8]  = static_cast<double>(screenW);
    c[9]  = static_cast<double>(screenH);
    c[10] = static_cast<double>(aimDistance);
    c[11] = static_cast<double>((aimSilent || aimSilent360 || aimSilent360Target) ? std::max(10.0f, aimSilentDistance) : aimDistance);
    c[13] = aimSilent ? 1.0 : 0.0;
    c[14] = (aimSilent360 || aimSilent360Target) ? 1.0 : 0.0;
    // Framebuffer & viewport metrics [16..21] expected by _pb_aim_screen
    c[16] = static_cast<double>(fbW);
    c[17] = static_cast<double>(fbH);
    c[18] = 0.0;
    c[19] = 0.0;
    c[20] = static_cast<double>(fbW);
    c[21] = static_cast<double>(fbH);
    c[25] = espHideBots ? 1.0 : 0.0;
    c[26] = espSkeleton ? 1.0 : 0.0;
    c[42] = nowEpochSec;
    c[44] = espMaster ? 1.0 : 0.0;
    const float clampedEspRange = std::isfinite(espRange) ? std::clamp(espRange, 50.f, 600.f) : 600.f;
    c[45] = static_cast<double>(aimDistance);
    c[46] = static_cast<double>(clampedEspRange);
    c[47] = (aimSilent || aimSilent360 || aimSilent360Target) ? 1.0 : 0.0;
    c[48] = static_cast<double>(aimSilentTargetId);
    c[54] = 1.0;
    // Native X-Ray stays enabled during recording; overlay hiding is separate.
    c[68] = espXRay ? 1.0 : 0.0;
    c[70] = enemyModelScaleEnabled && std::isfinite(enemyModelScale)
        ? std::clamp(enemyModelScale, kMinModelScale, kMaxModelScale) : 1.f;
    c[71] = playerModelScaleEnabled && std::isfinite(playerModelScale)
        ? std::clamp(playerModelScale, kMinModelScale, kMaxModelScale) : 1.f;
    c[72] = freezeThrownBombs ? 1.0 : 0.0;
    c[73] = gunScaleEnabled && std::isfinite(gunScale)
        ? std::clamp(gunScale, kMinModelScale, kMaxModelScale) : 1.f;
    c[74] = lootEsp ? 1.0 : 0.0;
    c[75] = static_cast<double>(clampedEspRange);
    c[77] = noGrass ? 1.0 : 0.0;
    c[78] = static_cast<double>(std::clamp(hitEffectMode, 0, 12));
    c[79] = speedHackEnabled && std::isfinite(speedHackScale)
        ? std::clamp(speedHackScale, 1.0f, 100.0f) : 0.0f;
    c[80] = wallWalkEnabled ? 1.0 : 0.0;
    c[81] = noFallDamageEnabled ? 1.0 : 0.0;
    c[82] = flyEnabled ? 1.0 : 0.0;
    c[83] = flyEnabled && std::isfinite(flySpeed)
        ? std::clamp(flySpeed, 1.0f, 100.0f) : 0.0f;
    c[84] = flyEnabled && std::isfinite(flyVertical)
        ? std::clamp(flyVertical, -1.0f, 1.0f) : 0.0f;
    c[85] = flyEnabled && std::isfinite(flyVerticalSpeed)
        ? std::clamp(flyVerticalSpeed, 1.0f, 150.0f) : 0.0f;
    c[99] = 0.0;

    std::ostringstream oss;
    oss.imbue(std::locale::classic());
    // Epoch seconds and entity IDs must survive the text protocol exactly.
    oss << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (int i = 0; i < 100; ++i) {
        if (i > 0) oss << ' ';
        oss << c[i];
    }
    return oss.str();
}

} // namespace Poseidon
