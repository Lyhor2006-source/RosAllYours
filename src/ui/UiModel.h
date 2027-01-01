#pragma once
#include <cstddef>
#include <vector>

namespace ui {

enum class Tab { Esp, Aimbot, Memory, Loot, Settings };

// Unified Dev@0xposeidon_c2 UI state — synced every frame into Poseidon::CheatConfig.
struct UiModel {
    Tab tab = Tab::Esp;
    bool menuOpen = false;

    // --- ESP tab ---
    bool espMaster = true;
    bool espShowBox = true;
    bool espSkeleton = false;
    bool espHealthBar = true;
    bool espPlayerName = true;
    bool espDistance = true;
    bool espEdgeArrows = false;
    bool espLines = false;
    int espBoxStyle = 1;              // 0=2D Box, 1=Corner Box
    int espLineOrigin = 2;            // 0=Top, 1=Crosshair, 2=Bottom, 3=Floating Bar
    float espLineHeight = 120.f;      // px, 20..500
    bool espHideBots = false;
    bool espEnemyCount = false;
    float espRange = 600.f;           // m, 50..1200
    bool espXRay = false;
    bool lootEsp = false;
    std::vector<int> selectedLootPropIds;

    // --- Aimbot tab ---
    bool masterAim = false;
    bool aimLock = false;             // Sticky 1:1 super-glue Aim Lock (ignores Aim Assist)
    int triggerMode = 3;              // 3 = Trigger: Scoped or Firing

    bool silentAim = false;
    bool silent360 = false;
    bool aimSilent360Target = false;
    int aimSilentTargetId = 0;
    float silentDistance = 150.f;     // m, 10..500

    float fov = 100.f;                // px, 20..500
    float aimRange = 350.f;           // m, 10..1000
    float aimAssist = 40.f;           // %, 10..100 (used when aimLock is OFF)

    bool visibleCheck = true;
    bool ignoreKnocked = true;
    bool targetBots = true;
    bool fovCircle = false;
    bool aimLine = false;
    int targetBone = 0;               // 0 = Dynamic Crosshair

    // --- Memory tab (session only) ---
    bool enemyModelScaleEnabled = false;
    bool playerModelScaleEnabled = false;
    float enemyModelScale = 1.f;
    float playerModelScale = 1.f;
    bool gunScaleEnabled = false;
    float gunScale = 1.f;
    bool freezeThrownBombs = false;
    bool noGrass = false;
    bool speedHackEnabled = false;
    float speedHackScale = 1.5f;
    bool wallWalkEnabled = false;
    bool noFallDamageEnabled = false;
    bool flyEnabled = false;
    float flySpeed = 12.0f;
    float flyVerticalSpeed = 25.0f;
    float flyVertical = 0.0f;
    float flyHudX = -1.f;
    float flyHudY = -1.f;
    int hitEffectMode = 0;

    static constexpr const char* kHitEffectModes[] = {
        "Default (Red)",
        "Ice Blue",
        "Green Blood",
        "Sakura Pink",
        "Purple Galaxy",
        "Gold Spark",
        "Frost White",
        "Water Blue",
        "Toxic Green",
        "Holiday Sparkle",
        "Rose Red",
        "Neon Cyan"
    };

    static constexpr int kHitEffectIds[] = {
        0, 1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12
    };

    // --- Settings tab ---
    bool espSpectatorCount = true;
    bool showFlyIcon = false;
    float spectatorX = -1.f;
    float spectatorY = -1.f;
    bool screenCrosshair = false;
    bool hideInRecordings = false;
    bool resetRequested = false;

    static constexpr const char* kTriggerModes[] = {
        "Trigger: Always",
        "Trigger: Scoped",
        "Trigger: Firing",
        "Trigger: Scoped or Firing",
    };
    static constexpr const char* kTargetBones[] = {
        "Dynamic Crosshair",
        "Head",
        "Chest",
        "Pelvis",
    };
    static constexpr const char* kBoxStyles[] = {
        "2D Box",
        "Corner Box",
    };
    static constexpr const char* kLineOrigins[] = {
        "Line: Top",
        "Line: Crosshair",
        "Line: Bottom",
    };

    static constexpr int kFrameHistory = 120;
    float frameMs[kFrameHistory] = {};
    int frameHead = 0;
    int frameCount = 0;

    void PushFrameMs(float ms) {
        frameMs[frameHead] = ms;
        frameHead = (frameHead + 1) % kFrameHistory;
        if (frameCount < kFrameHistory) ++frameCount;
    }

    int Linearize(float* out) const {
        const int start = (frameHead - frameCount + kFrameHistory) % kFrameHistory;
        for (int i = 0; i < frameCount; ++i) out[i] = frameMs[(start + i) % kFrameHistory];
        return frameCount;
    }
};

}  // namespace ui
