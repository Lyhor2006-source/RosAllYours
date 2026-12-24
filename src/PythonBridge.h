#pragma once

#include "CheatConfig.h"
#include <memory>
#include <string>
#include <vector>

namespace Poseidon {

class PythonBridge {
public:
    static PythonBridge& Instance();

    void Start();
    void Stop();

    void UpdateScreenMetrics(float width, float height, float scaleX, float scaleY);
    void SetLootSelection(const std::vector<int>& ids);

    std::shared_ptr<const EspSnapshot> GetLatestSnapshot() const;
    std::shared_ptr<const LootSnapshot> GetLatestLoot() const;
    std::shared_ptr<const LootCatalog> GetLootCatalog() const;
    void DrainBloodHits(std::vector<BloodHitEvent>& out);

    std::string GetStatus() const;
    bool ExportErrorLog() const;

private:
    PythonBridge() = default;
    void WorkerLoop();
    bool BootstrapSupportScript();
    void WriteAimConfig(const CheatConfig& cfg, float screenW, float screenH, float scaleX, float scaleY);
    void ReadSurfaceData(float screenW, float screenH, float scaleX, float scaleY);
    void ReadLootData(float screenW, float screenH, float scaleX, float scaleY);
    void ReadBloodHits(float screenW, float screenH, float scaleX, float scaleY);
    void ReadLootCatalog();
    void WriteLootSelection();

    std::string workDir_;
    bool running_ = false;
    bool injected_ = false;
    float screenW_ = 0.0f;
    float screenH_ = 0.0f;
    float scaleX_ = 1.0f;
    float scaleY_ = 1.0f;
    std::shared_ptr<const EspSnapshot> latestSnap_;
    std::shared_ptr<const LootSnapshot> latestLoot_;
    std::shared_ptr<const LootCatalog> lootCatalog_;
    std::vector<BloodHitEvent> pendingBloodHits_;
    int lastBloodHitSeq_ = 0;
    std::vector<int> lootSelection_;
    std::vector<int> lootSelectionWritten_;
    bool lootSelectionFileReady_ = false;
    std::string status_ = "Idle";
};

} // namespace Poseidon
