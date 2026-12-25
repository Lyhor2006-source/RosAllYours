#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace Poseidon {

inline constexpr float kMinModelScale = 0.5f;
inline constexpr float kMaxModelScale = 4.f;

enum class BoxStyle : int {
    Box2D = 0,
    CornerBox = 1,
};

enum class LineOrigin : int {
    Top = 0,
    Crosshair = 1,
    Bottom = 2,
    FloatingBar = 3,
};

enum class TriggerMode : int {
    Always = 0,
    Scoped = 1,
    Firing = 2,
    ScopedOrFiring = 3,
};

struct CheatConfig {
    bool menuOpen = false;
    int activeTab = 0;

    // Visuals / ESP
    bool espMaster = true;
    bool espLines = true;
    bool espShowBox = true;
    bool espSkeleton = false;
    bool espHealthBar = true;
    bool espPlayerName = true;
    bool espDistance = true;
    bool espEdgeArrows = false;
    bool espEnemyCount = true;
    bool espXRay = false;
    bool lootEsp = false;
    std::vector<int> selectedLootPropIds;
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
    float flyVertical = 0.0f; // -1=Down, 0=Hover, +1=Up (driven by floating Fly HUD)
    int hitEffectMode = 0; // 0=Default Red, 1..12=Real 3D BulletSfxDict presets
    int espBoxStyle = static_cast<int>(BoxStyle::CornerBox);
    int espLineOrigin = static_cast<int>(LineOrigin::Top);
    float espLineHeight = 120.0f;
    float espRange = 600.0f;
    bool espHideBots = false;

    // Aimbot
    bool aimMaster = false;
    bool aimLock = false;
    int aimTriggerMode = static_cast<int>(TriggerMode::Always);
    float aimFovRadius = 120.0f;
    float aimDistance = 300.0f;
    float aimSmoothness = 5.0f;
    float aimPower = 1.0f;
    int aimBoneMode = 3; // 0=Head, 1=Chest, 2=Pelvis, 3=Dynamic Crosshair
    bool aimSilent = false;
    bool aimSilent360 = false;
    bool aimSilent360Target = false;
    int aimSilentTargetId = 0;
    float aimSilentDistance = 150.0f;
    bool aimVisibleCheck = true;
    bool aimIgnoreKnocked = true;
    bool aimShowFovCircle = true;
    bool aimShowLine = false;

    // Preferences
    bool settingsCrosshair = false;
    bool settingsHideInRecordings = false;
    bool captureProtectionActive = false;
    bool screenRecordingActive = false;

    void resetDefaults() {
        *this = CheatConfig{};
    }

    std::string serializeAimCfg(float screenW, float screenH, float scaleX, float scaleY, double nowEpochSec) const;
};

struct BoneJoint {
    bool valid = false;
    float x = 0.0f;
    float y = 0.0f;
};

struct EspEntity {
    float footX = 0.0f, footY = 0.0f;
    float headX = 0.0f, headY = 0.0f;
    float offscreenAngleRad = 0.0f;
    bool onScreen = false;
    float worldX = 0.0f, worldY = 0.0f, worldZ = 0.0f;
    float velX = 0.0f, velY = 0.0f, velZ = 0.0f;
    int hp = 0;
    int maxHp = 100;
    bool isEnemy = true;
    bool isVisible = false;
    float distance = 0.0f; // BigWorld units (divide by 10.0 for meters)
    bool isKnocked = false;
    bool isBot = false;
    int teamId = 0;
    int shield = 0;
    int maxShield = 0;
    bool inVehicle = false;
    int entityId = 0;
    std::string name;
    std::vector<BoneJoint> bones;
};

struct EspSnapshot {
    int playerCount = 0;
    float localPos[9] = {0}; // [0..2]=playerPos, [3..5]=camPos, [6..8]=viewDir
    int mode = 0;
    int battleState = -2;
    bool aimTriggered = false;
    int spectatorCount = 0;
    double timestampSec = 0.0;
    std::vector<EspEntity> entities;
};

struct LootItem {
    float x = 0.0f, y = 0.0f;
    float distance = 0.0f; // meters
    int propId = 0;
    int kind = 0; // 1 gun, 2 ammo, 3 scope
    std::string name;
};

struct BloodHitEvent {
    int seq = 0;
    float x = 0.0f, y = 0.0f;
    float distance = 15.0f;
};

struct LootSnapshot {
    double timestampSec = 0.0;
    std::vector<LootItem> items;
};

struct LootCatalogItem {
    int kind = 0;
    int propId = 0;
    std::string name;
};

struct LootCatalog {
    std::vector<LootCatalogItem> items;
};

CheatConfig& GetConfig();

} // namespace Poseidon
