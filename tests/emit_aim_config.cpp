#include "CheatConfig.h"

#include <cstdlib>
#include <iostream>

// Test fixture using the production serializer, including the owner heartbeat.
int main(int argc, char** argv) {
    if (argc != 4) return 2;
    const int mode = std::atoi(argv[1]);
    if (mode < 1 || mode > 3) return 2;
    Poseidon::CheatConfig cfg;
    cfg.aimSilent = mode == 1;
    cfg.aimSilent360 = mode == 2;
    cfg.aimSilent360Target = mode == 3;
    cfg.aimSilentTargetId = mode == 3 ? std::atoi(argv[3]) : 0;
    cfg.aimFovRadius = 50.f;
    cfg.aimSilentDistance = 100.f;
    cfg.aimDistance = 300.f;
    cfg.aimVisibleCheck = false;
    cfg.aimBoneMode = 0;
    std::cout << cfg.serializeAimCfg(200.f, 200.f, 1.f, 1.f, std::strtod(argv[2], nullptr));
    return 0;
}
