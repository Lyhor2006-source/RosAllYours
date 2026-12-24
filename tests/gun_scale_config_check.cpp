#include "CheatConfig.h"

#include <cassert>
#include <sstream>
#include <string>

static double slot(const Poseidon::CheatConfig& cfg, int index) {
    std::istringstream stream(cfg.serializeAimCfg(200, 200, 1, 1, 1797372000.125));
    double value = 0;
    for (int i = 0; i <= index; ++i) stream >> value;
    return value;
}

int main() {
    Poseidon::CheatConfig cfg;
    assert(slot(cfg, 73) == 1.0);
    cfg.gunScaleEnabled = true;
    cfg.gunScale = 2.5f;
    assert(slot(cfg, 73) == 2.5);
    cfg.gunScale = 10.f;
    assert(slot(cfg, 73) == 4.0);
    cfg.gunScaleEnabled = false;
    assert(slot(cfg, 73) == 1.0);
    assert(slot(cfg, 74) == 0.0);
    cfg.lootEsp = true;
    cfg.espRange = 450.f;
    assert(slot(cfg, 74) == 1.0);
    assert(slot(cfg, 75) == 450.0);
    assert(slot(cfg, 46) == 450.0);
    cfg.espRange = 1200.f;
    assert(slot(cfg, 75) == 600.0);
    assert(slot(cfg, 46) == 600.0);
}
