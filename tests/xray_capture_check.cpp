#include "CheatConfig.h"
#include <cassert>
#include <cstdio>
#include <sstream>

int main() {
    Poseidon::CheatConfig cfg;
    cfg.espSkeleton = false;
    for (bool xray : {false, true}) {
        for (bool hide : {false, true}) {
            for (bool recording : {false, true}) {
                cfg.espXRay = xray;
                cfg.settingsHideInRecordings = hide;
                cfg.screenRecordingActive = recording;
                double slots[100];
                std::istringstream input(cfg.serializeAimCfg(300,250,1,1,1797372000.125));
                for (double& slot : slots) assert(input >> slot);
                assert(slots[68] == (xray ? 1. : 0.));
                assert(slots[69] == 0.);
                assert(slots[26] == 0.);
            }
        }
    }
    std::puts("Native X-Ray stays enabled independently of recording/overlay hiding");
}
