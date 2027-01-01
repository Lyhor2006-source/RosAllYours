#import <CommonCrypto/CommonCryptor.h>
#import <CommonCrypto/CommonDigest.h>
#import <CommonCrypto/CommonHMAC.h>
#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

#include "PythonBridge.h"
#include "DiagnosticFile.h"
#include "IosPythonRuntime.h"
#include "KeyAuth.h"
#include "RosPayloadData.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <sstream>
#include <sys/stat.h>
#include <thread>
#include <utility>

namespace Poseidon {

namespace {

std::mutex gBridgeMtx;
inline const char* SkipSpaces(const char* p, const char* end) {
    while (p < end && (*p == ' ' || *p == '\t' || *p == '\r')) ++p;
    return p;
}

inline bool ParseFloat(const char*& p, const char* end, float& out) {
    p = SkipSpaces(p, end);
    if (p >= end) return false;
    char* next = nullptr;
    out = std::strtof(p, &next);
    if (next == p || next > end) return false;
    p = next;
    return true;
}

inline bool ParseInt(const char*& p, const char* end, int& out) {
    p = SkipSpaces(p, end);
    if (p >= end) return false;
    char* next = nullptr;
    long v = std::strtol(p, &next, 10);
    if (next == p || next > end) return false;
    out = static_cast<int>(v);
    p = next;
    return true;
}

inline bool ParseToken(const char*& p, const char* end, std::string& out) {
    p = SkipSpaces(p, end);
    if (p >= end) return false;
    const char* start = p;
    while (p < end && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n' && *p != '|') ++p;
    if (p == start) return false;
    out.assign(start, static_cast<size_t>(p - start));
    return true;
}

double SteadySeconds() {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}

double EpochSeconds() {
    using namespace std::chrono;
    return duration<double>(system_clock::now().time_since_epoch()).count();
}

std::pair<float, float> MapProjectedPoint(float x, float y, float width, float height,
                                          float scaleX, float scaleY, int mode) {
    if (mode == 1 || (std::fabs(x) <= 2.0f && std::fabs(y) <= 2.0f)) {
        return {x * width, y * height};
    }
    return {x / std::max(1.0f, scaleX), y / std::max(1.0f, scaleY)};
}

} // namespace

PythonBridge& PythonBridge::Instance() {
    static PythonBridge inst;
    return inst;
}

void PythonBridge::Start() {
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    if (running_) return;

    @autoreleasepool {
        NSArray<NSString*>* caches = NSSearchPathForDirectoriesInDomains(NSCachesDirectory, NSUserDomainMask, YES);
        NSString* base = caches.firstObject ?: NSTemporaryDirectory();
        NSString* dir = [base stringByAppendingPathComponent:@"0xposeidon"];
        [[NSFileManager defaultManager] createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:nil];
        workDir_ = dir.UTF8String ? dir.UTF8String : "/tmp";
        std::remove((workDir_ + "/.surface_data.bin").c_str());
        std::remove((workDir_ + "/.loot_data.txt").c_str());
        std::remove((workDir_ + "/.loot_select.txt").c_str());
        lootSelectionFileReady_ = false;
    }

    running_ = true;
    std::thread(&PythonBridge::WorkerLoop, this).detach();
}

void PythonBridge::Stop() {
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    running_ = false;
}

void PythonBridge::UpdateScreenMetrics(float width, float height, float scaleX, float scaleY) {
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    screenW_ = width;
    screenH_ = height;
    scaleX_  = scaleX;
    scaleY_  = scaleY;
}

void PythonBridge::SetLootSelection(const std::vector<int>& ids) {
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    if (lootSelection_ != ids) lootSelection_ = ids;
}

std::shared_ptr<const EspSnapshot> PythonBridge::GetLatestSnapshot() const {
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    if (!latestSnap_ || SteadySeconds() - latestSnap_->timestampSec > 0.35) return nullptr;
    return latestSnap_;
}

std::shared_ptr<const LootSnapshot> PythonBridge::GetLatestLoot() const {
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    if (!latestLoot_ || SteadySeconds() - latestLoot_->timestampSec > 1.0) return nullptr;
    return latestLoot_;
}

std::shared_ptr<const LootCatalog> PythonBridge::GetLootCatalog() const {
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    return lootCatalog_;
}

std::string PythonBridge::GetStatus() const {
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    return status_;
}

bool PythonBridge::ExportErrorLog() const {
    std::string dir;
    std::string curStatus;
    {
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        dir = workDir_;
        curStatus = status_;
    }
    std::string content;
    if (!dir.empty()) {
        auto appendFile = [&](const char* label, const char* relPath) {
            return AppendDiagnosticFile(content, label, dir + relPath);
        };
        if (!appendFile("[py_err_full]", "/.py_err_full.txt")) {
            appendFile("[py_err]", "/.py_err.txt");
        }
        appendFile("[movement-state.json]", "/movement-state.json");
        appendFile("[fly-state.json]", "/fly-state.json");
    }
    @autoreleasepool {
        NSDictionary<NSString*, NSString*>* env = [[NSProcessInfo processInfo] environment];
        NSArray<NSString*>* sortedKeys = [[env allKeys] sortedArrayUsingSelector:@selector(compare:)];
        std::string stEnv;
        std::string guardPath;
        for (NSString* key in sortedKeys) {
            if (![key hasPrefix:@"ST_"]) continue;
            NSString* val = env[key];
            if ([key isEqualToString:@"ST_GUARD"] && val.length > 0 && val.UTF8String) {
                guardPath = val.UTF8String;
            }
            const char* k = key.UTF8String;
            const char* v = ([key isEqualToString:@"ST_KC_TOKEN"]) ? "<redacted>" : (val.UTF8String ? val.UTF8String : "");
            if (k) {
                stEnv += k;
                stEnv += "=";
                stEnv += v;
                stEnv += "\n";
            }
        }
        if (!stEnv.empty()) {
            if (!content.empty()) content += "\n";
            content += "[st_env]\n" + stEnv;
        }
        if (guardPath.empty()) {
            NSArray<NSString*>* caches = NSSearchPathForDirectoriesInDomains(NSCachesDirectory, NSUserDomainMask, YES);
            if (caches.firstObject) {
                NSString* p = [caches.firstObject stringByAppendingPathComponent:@"st_guard.json"];
                if (p.UTF8String) guardPath = p.UTF8String;
            }
        }
        if (!guardPath.empty()) {
            AppendDiagnosticFile(content, "[st_guard.json]", guardPath);
        }
    }
    if (content.empty()) {
        content = curStatus;
    } else {
        content = "[status] " + curStatus + "\n" + content;
    }
    @autoreleasepool {
        NSString* text = [NSString stringWithUTF8String:content.c_str()];
        if (text) {
            [UIPasteboard generalPasteboard].string = text;
            NSArray<NSString*>* docs = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
            if (docs.firstObject) {
                NSString* outPath = [docs.firstObject stringByAppendingPathComponent:@"poseidon_error.txt"];
                [text writeToFile:outPath atomically:YES encoding:NSUTF8StringEncoding error:nil];
            }
            return true;
        }
    }
    return false;
}

bool PythonBridge::BootstrapSupportScript() {
    if (!KeyAuth::IsAuthorized()) {
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        status_ = "Waiting for license activation";
        return false;
    }

    if (!IosPythonRuntime::IsPythonInitialized()) {
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        status_ = "Waiting for Python: " + IosPythonRuntime::GetDiagnostics();
        return false;
    }

    std::uint8_t masterKey[32] = {};
    if (!KeyAuth::GetPayloadKey(masterKey)) {
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        status_ = "Payload authorization pending";
        return false;
    }

    auto zeroMem = [](void* ptr, std::size_t len) {
        volatile std::uint8_t* p = static_cast<volatile std::uint8_t*>(ptr);
        while (len--) {
            *p++ = 0;
        }
    };

    std::vector<std::uint8_t> blob;
    if (!KeyAuth::TakePayloadBlob(blob) || blob.size() <= 48) {
        zeroMem(masterKey, sizeof(masterKey));
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        status_ = "Waiting for server payload";
        return false;
    }

    const std::uint8_t* payloadIv = blob.data();
    const std::uint8_t* payloadHmac = blob.data() + 16;
    const std::uint8_t* payloadCipher = blob.data() + 48;
    const std::size_t payloadCipherLen = blob.size() - 48;

    std::uint8_t encKey[CC_SHA256_DIGEST_LENGTH] = {};
    std::uint8_t macKey[CC_SHA256_DIGEST_LENGTH] = {};
    {
        CC_SHA256_CTX ctx;
        CC_SHA256_Init(&ctx);
        CC_SHA256_Update(&ctx, masterKey, sizeof(masterKey));
        CC_SHA256_Update(&ctx, "enc", 3);
        CC_SHA256_Final(encKey, &ctx);

        CC_SHA256_Init(&ctx);
        CC_SHA256_Update(&ctx, masterKey, sizeof(masterKey));
        CC_SHA256_Update(&ctx, "mac", 3);
        CC_SHA256_Final(macKey, &ctx);
    }
    zeroMem(masterKey, sizeof(masterKey));

    std::uint8_t computedMac[CC_SHA256_DIGEST_LENGTH] = {};
    {
        CCHmacContext hmacCtx;
        CCHmacInit(&hmacCtx, kCCHmacAlgSHA256, macKey, sizeof(macKey));
        CCHmacUpdate(&hmacCtx, payloadIv, 16);
        CCHmacUpdate(&hmacCtx, payloadCipher, payloadCipherLen);
        CCHmacFinal(&hmacCtx, computedMac);
    }
    zeroMem(macKey, sizeof(macKey));

    std::uint8_t diff = 0;
    for (std::size_t i = 0; i < sizeof(computedMac); ++i) {
        diff |= (computedMac[i] ^ payloadHmac[i]);
    }
    zeroMem(computedMac, sizeof(computedMac));
    if (diff != 0) {
        zeroMem(encKey, sizeof(encKey));
        zeroMem(blob.data(), blob.size());
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        status_ = "Payload key mismatch; install matching build";
        return false;
    }

    std::string plaintext(payloadCipherLen, '\0');
    CCCryptorRef cryptor = nullptr;
    CCCryptorStatus st = CCCryptorCreateWithMode(
        kCCDecrypt,
        kCCModeCTR,
        kCCAlgorithmAES,
        ccNoPadding,
        payloadIv,
        encKey,
        sizeof(encKey),
        nullptr,
        0,
        0,
        kCCModeOptionCTR_BE,
        &cryptor);
    zeroMem(encKey, sizeof(encKey));
    if (st != kCCSuccess || !cryptor) {
        if (cryptor) CCCryptorRelease(cryptor);
        zeroMem(blob.data(), blob.size());
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        status_ = "Payload decrypt init failed";
        return false;
    }

    size_t outMoved = 0;
    st = CCCryptorUpdate(
        cryptor,
        payloadCipher,
        payloadCipherLen,
        &plaintext[0],
        plaintext.size(),
        &outMoved);
    CCCryptorRelease(cryptor);
    zeroMem(blob.data(), blob.size());
    blob.clear();
    if (st != kCCSuccess || outMoved != plaintext.size()) {
        zeroMem(&plaintext[0], plaintext.size());
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        status_ = "Payload decryption failed";
        return false;
    }

    const std::string errPath = workDir_ + "/.py_err.txt";
    const std::string errFullPath = workDir_ + "/.py_err_full.txt";
    std::remove(errPath.c_str());
    std::remove(errFullPath.c_str());

    static const char kMovementScript[] =
#include "MovementScript.inc"
    ;
    plaintext.append("\n");
    plaintext.append(kMovementScript);

    static const char kNoFallDamageScript[] =
#include "NoFallDamageScript.inc"
    ;
    plaintext.append("\n");
    plaintext.append(kNoFallDamageScript);

    static const char kFlyScript[] =
#include "FlyScript.inc"
    ;
    plaintext.append("\n");
    plaintext.append(kFlyScript);

    std::string escaped;
    escaped.reserve(plaintext.size() + 256);
    for (unsigned char c : plaintext) {
        if (c == '\\') escaped += "\\\\";
        else if (c == '\'') escaped += "\\'";
        else if (c == '\n') escaped += "\\n";
        else if (c == '\r') escaped += "\\r";
        else escaped.push_back(static_cast<char>(c));
    }
    zeroMem(&plaintext[0], plaintext.size());

    std::string script =
        "import sys, os\n"
        "_POSEIDON_DIR = '" + workDir_ + "'\n"
        "try:\n"
        "    exec(compile('" + escaped + "', '<poseidon>', 'exec'), globals(), globals())\n"
        "except BaseException as _pe:\n"
        "    try:\n"
        "        import sys as _sys, traceback as _tb\n"
        "        _full = _tb.format_exc()\n"
        "        _frames = _tb.extract_tb(_sys.exc_info()[2])\n"
        "        _ln = _frames[-1][1] if _frames else 0\n"
        "        _s = str(_pe).replace('global name ', '').replace(' is not defined', '')\n"
        "        _msg = '%s L%s' % (_s, _ln)\n"
        "    except BaseException:\n"
        "        _full = repr(_pe)\n"
        "        _msg = _full\n"
        "    try:\n"
        "        open('" + errPath + "', 'wb').write(_msg.encode('utf-8', 'replace') if not isinstance(_msg, str) else _msg)\n"
        "        open('" + errFullPath + "', 'wb').write(_full.encode('utf-8', 'replace') if not isinstance(_full, str) else _full)\n"
        "    except BaseException:\n"
        "        pass\n"
        "    raise\n";
    zeroMem(&escaped[0], escaped.size());

    __block bool ok = false;
    __block std::string err;
    const std::string* scriptPtr = &script;
    if ([NSThread isMainThread]) {
        ok = IosPythonRuntime::Execute(*scriptPtr, &err);
    } else {
        dispatch_sync(dispatch_get_main_queue(), ^{
            ok = IosPythonRuntime::Execute(*scriptPtr, &err);
        });
    }
    zeroMem(&script[0], script.size());
    if (!ok) {
        if (std::FILE* ef = std::fopen(errPath.c_str(), "rb")) {
            char buf[512] = {};
            const size_t n = std::fread(buf, 1, sizeof(buf) - 1, ef);
            std::fclose(ef);
            if (n > 0) {
                err.assign(buf, n);
            }
        }
    }
    if (ok) {
        KeyAuth::ClearPayloadBlob();
    }

    {
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        status_ = !ok ? ("Payload error: " + err) : "Python support active";
    }
    return ok;
}

void PythonBridge::WriteAimConfig(const CheatConfig& cfg, float screenW, float screenH, float scaleX, float scaleY) {
    struct CfgSig {
        bool aimMaster, aimLock, aimVisibleCheck, aimIgnoreKnocked;
        bool aimSilent, aimSilent360, aimSilent360Target;
        bool espMaster, espHideBots, espSkeleton, espXRay, settingsHideInRecordings, screenRecordingActive;
        bool enemyModelScaleEnabled, playerModelScaleEnabled;
        bool freezeThrownBombs;
        bool noGrass;
        bool speedHackEnabled;
        bool wallWalkEnabled;
        bool noFallDamageEnabled;
        bool flyEnabled;
        int hitEffectMode;
        bool gunScaleEnabled;
        bool lootEsp;
        int aimTriggerMode, aimBoneMode, aimSilentTargetId;
        float aimFovRadius, aimSmoothness, aimPower, aimDistance, aimSilentDistance;
        float enemyModelScale, playerModelScale;
        float gunScale;
        float speedHackScale;
        float flySpeed;
        float flyVerticalSpeed;
        float flyVertical;
        float espRange;
        float screenW, screenH, scaleX, scaleY;
        bool operator==(const CfgSig& o) const { return std::memcmp(this, &o, sizeof(CfgSig)) == 0; }
    };
    static CfgSig sLastSig{};
    static bool sHasSig = false;
    static double sLastWriteSec = 0.0;

    CfgSig sig{};
    sig.aimMaster = cfg.aimMaster;
    sig.aimLock = cfg.aimLock;
    sig.aimVisibleCheck = cfg.aimVisibleCheck;
    sig.aimIgnoreKnocked = cfg.aimIgnoreKnocked;
    sig.aimSilent = cfg.aimSilent;
    sig.aimSilent360 = cfg.aimSilent360;
    sig.aimSilent360Target = cfg.aimSilent360Target;
    sig.espMaster = cfg.espMaster;
    sig.espHideBots = cfg.espHideBots;
    sig.espSkeleton = cfg.espSkeleton;
    sig.espXRay = cfg.espXRay;
    sig.settingsHideInRecordings = cfg.settingsHideInRecordings;
    sig.screenRecordingActive = cfg.screenRecordingActive;
    sig.aimTriggerMode = cfg.aimTriggerMode;
    sig.aimBoneMode = cfg.aimBoneMode;
    sig.aimSilentTargetId = cfg.aimSilentTargetId;
    sig.aimFovRadius = cfg.aimFovRadius;
    sig.aimSmoothness = cfg.aimSmoothness;
    sig.aimPower = cfg.aimPower;
    sig.aimDistance = cfg.aimDistance;
    sig.aimSilentDistance = cfg.aimSilentDistance;
    sig.enemyModelScale = cfg.enemyModelScale;
    sig.playerModelScale = cfg.playerModelScale;
    sig.enemyModelScaleEnabled = cfg.enemyModelScaleEnabled;
    sig.playerModelScaleEnabled = cfg.playerModelScaleEnabled;
    sig.freezeThrownBombs = cfg.freezeThrownBombs;
    sig.noGrass = cfg.noGrass;
    sig.speedHackEnabled = cfg.speedHackEnabled;
    sig.speedHackScale = cfg.speedHackScale;
    sig.wallWalkEnabled = cfg.wallWalkEnabled;
    sig.noFallDamageEnabled = cfg.noFallDamageEnabled;
    sig.flyEnabled = cfg.flyEnabled;
    sig.flySpeed = cfg.flySpeed;
    sig.flyVerticalSpeed = cfg.flyVerticalSpeed;
    sig.flyVertical = cfg.flyVertical;
    sig.hitEffectMode = cfg.hitEffectMode;
    sig.gunScaleEnabled = cfg.gunScaleEnabled;
    sig.gunScale = cfg.gunScale;
    sig.lootEsp = cfg.lootEsp;
    sig.espRange = cfg.espRange;
    sig.screenW = screenW;
    sig.screenH = screenH;
    sig.scaleX = scaleX;
    sig.scaleY = scaleY;

    const double nowSteady = SteadySeconds();
    const double heartbeatSec = (cfg.aimSilent || cfg.aimSilent360 || cfg.aimSilent360Target) ? 0.5 : 1.5;
    if (sHasSig && sig == sLastSig && (nowSteady - sLastWriteSec) < heartbeatSec) {
        return;
    }
    sLastSig = sig;
    sHasSig = true;
    sLastWriteSec = nowSteady;

    std::string tmpPath = workDir_ + "/aim_cfg.txt.tmp";
    std::string dstPath = workDir_ + "/aim_cfg.txt";
    std::string content = cfg.serializeAimCfg(screenW, screenH, scaleX, scaleY, EpochSeconds());
    if (std::FILE* fp = std::fopen(tmpPath.c_str(), "wb")) {
        std::fwrite(content.data(), 1, content.size(), fp);
        std::fclose(fp);
        std::rename(tmpPath.c_str(), dstPath.c_str());
    }
}

void PythonBridge::ReadSurfaceData(float screenW, float screenH, float scaleX, float scaleY) {
    if (screenW <= 0.0f || screenH <= 0.0f) return;

    std::string path = workDir_ + "/.surface_data.bin";
    struct stat st{};
    if (stat(path.c_str(), &st) != 0 || st.st_size <= 0) return;

    static time_t sLastMtimeSec = 0;
    static long sLastMtimeNsec = 0;
    static off_t sLastSize = -1;
    if (st.st_mtimespec.tv_sec == sLastMtimeSec &&
        st.st_mtimespec.tv_nsec == sLastMtimeNsec &&
        st.st_size == sLastSize) {
        return;
    }
    sLastMtimeSec = st.st_mtimespec.tv_sec;
    sLastMtimeNsec = st.st_mtimespec.tv_nsec;
    sLastSize = st.st_size;

    static std::string raw;
    raw.resize(static_cast<size_t>(st.st_size));
    std::FILE* fp = std::fopen(path.c_str(), "rb");
    if (!fp) return;
    const size_t got = std::fread(&raw[0], 1, raw.size(), fp);
    std::fclose(fp);
    if (got == 0) return;
    raw.resize(got);

    // _pb_publish() in 0xposeidon_hariki.py XOR-scrambles .surface_data.bin with 0x5A
    if (raw[0] != '0' && (raw[0] < '1' || raw[0] > '9')) {
        for (char& ch : raw) {
            ch = static_cast<char>(static_cast<unsigned char>(ch) ^ 0x5Au);
        }
    }

    const char* cur = raw.data();
    const char* dataEnd = cur + raw.size();
    const char* nl = static_cast<const char*>(std::memchr(cur, '\n', static_cast<size_t>(dataEnd - cur)));
    const char* hdrEnd = nl ? nl : dataEnd;
    if (hdrEnd == cur) return;

    auto snap = std::make_shared<EspSnapshot>();
    snap->timestampSec = SteadySeconds();

    if ((hdrEnd - cur == 1 && cur[0] == '0') || (hdrEnd - cur == 2 && cur[0] == '0' && cur[1] == '\r')) {
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        latestSnap_ = std::move(snap);
        return;
    }

    {
        const char* hp = cur;
        int trigInt = 0;
        ParseInt(hp, hdrEnd, snap->playerCount);
        for (int i = 0; i < 9; ++i) ParseFloat(hp, hdrEnd, snap->localPos[i]);
        ParseInt(hp, hdrEnd, snap->mode);
        ParseInt(hp, hdrEnd, snap->battleState);
        ParseInt(hp, hdrEnd, trigInt);
        snap->aimTriggered = (trigInt != 0);
        int specInt = 0;
        if (ParseInt(hp, hdrEnd, specInt) && specInt >= 0) {
            snap->spectatorCount = specInt;
        }
    }

    const float* view = snap->localPos;
    const float dir2 = view[6] * view[6] + view[7] * view[7] + view[8] * view[8];
    const bool dirKnown = std::isfinite(dir2) && dir2 > 0.000001f;
    const float camYaw = std::atan2(view[6], view[8]);
    snap->entities.reserve(32);

    cur = nl ? (nl + 1) : dataEnd;
    while (cur < dataEnd) {
        const char* lineEnd = static_cast<const char*>(std::memchr(cur, '\n', static_cast<size_t>(dataEnd - cur)));
        const char* nextCur = lineEnd ? (lineEnd + 1) : dataEnd;
        if (!lineEnd) lineEnd = dataEnd;
        if (lineEnd > cur && *(lineEnd - 1) == '\r') --lineEnd;
        if (lineEnd == cur) {
            cur = nextCur;
            continue;
        }

        const char* pipe1 = static_cast<const char*>(std::memchr(cur, '|', static_cast<size_t>(lineEnd - cur)));
        const char* mainEnd = pipe1 ? pipe1 : lineEnd;
        const char* pipe2 = pipe1 ? static_cast<const char*>(std::memchr(pipe1 + 1, '|', static_cast<size_t>(lineEnd - (pipe1 + 1)))) : nullptr;

        EspEntity e;
        float rawFootX = 0.0f, rawFootY = 0.0f, rawHeadX = 0.0f, rawHeadY = 0.0f;
        int on = 0, enemy = 0, vis = 0, kn = 0, bot = 0, inVeh = 0;
        const char* p = cur;
        if (!(ParseFloat(p, mainEnd, rawFootX) && ParseFloat(p, mainEnd, rawFootY) &&
              ParseFloat(p, mainEnd, rawHeadX) && ParseFloat(p, mainEnd, rawHeadY) &&
              ParseInt(p, mainEnd, on) &&
              ParseFloat(p, mainEnd, e.worldX) && ParseFloat(p, mainEnd, e.worldY) && ParseFloat(p, mainEnd, e.worldZ) &&
              ParseFloat(p, mainEnd, e.velX) && ParseFloat(p, mainEnd, e.velY) && ParseFloat(p, mainEnd, e.velZ) &&
              ParseInt(p, mainEnd, e.hp) && ParseInt(p, mainEnd, e.maxHp) &&
              ParseInt(p, mainEnd, enemy) && ParseInt(p, mainEnd, vis) &&
              ParseFloat(p, mainEnd, e.distance) &&
              ParseInt(p, mainEnd, kn) && ParseInt(p, mainEnd, bot) &&
              ParseInt(p, mainEnd, e.teamId) && ParseInt(p, mainEnd, e.shield) && ParseInt(p, mainEnd, e.maxShield) &&
              ParseInt(p, mainEnd, inVeh) && ParseInt(p, mainEnd, e.entityId) &&
              ParseToken(p, mainEnd, e.name))) {
            cur = nextCur;
            continue;
        }

        const float dx = e.worldX - view[3];
        const float dy = e.worldY - view[4];
        const float dz = e.worldZ - view[5];
        const float depth = dx * view[6] + dy * view[7] + dz * view[8];
        const bool front = !dirKnown || (std::isfinite(depth) && depth > 0.0f);
        e.offscreenAngleRad = std::atan2(dx, dz) - camYaw;

        const auto feet = MapProjectedPoint(rawFootX, rawFootY, screenW, screenH, scaleX, scaleY, snap->mode);
        const auto head = MapProjectedPoint(rawHeadX, rawHeadY, screenW, screenH, scaleX, scaleY, snap->mode);
        e.footX = feet.first;
        e.footY = feet.second;
        e.headX = head.first;
        e.headY = head.second;

        const float boxH = std::max(8.0f, std::fabs(e.footY - e.headY));
        const float centerX = (e.footX + e.headX) * 0.5f;
        const float minY = std::min(e.headY, e.footY);
        const float maxY = std::max(e.headY, e.footY);
        const bool finiteProj = std::isfinite(rawFootX) && std::isfinite(rawFootY) &&
                                std::isfinite(rawHeadX) && std::isfinite(rawHeadY) &&
                                std::fabs(rawFootX) < 99990.0f && std::fabs(rawFootY) < 99990.0f &&
                                std::fabs(rawHeadX) < 99990.0f && std::fabs(rawHeadY) < 99990.0f;

        e.onScreen = (on != 0) && front && finiteProj &&
                     std::isfinite(centerX) && std::isfinite(minY) && std::isfinite(maxY) &&
                     centerX >= 0.0f && centerX <= screenW &&
                     maxY >= 0.0f && minY <= screenH &&
                     boxH <= screenH * 2.0f;
        if (!e.onScreen && on != 0 && front && finiteProj) {
            e.offscreenAngleRad = std::atan2(centerX - screenW * 0.5f,
                                             screenH * 0.5f - (e.footY + e.headY) * 0.5f);
        }

        e.isEnemy   = (enemy != 0);
        e.isVisible = (vis != 0);
        e.isKnocked = (kn != 0);
        e.isBot     = (bot != 0);
        e.inVehicle = (inVeh != 0);

        if (pipe1) {
            const char* bp = pipe1 + 1;
            const char* bEnd = pipe2 ? pipe2 : lineEnd;
            if (bp < bEnd) {
                e.bones.reserve(16);
                while (bp < bEnd) {
                    const char* semi = static_cast<const char*>(std::memchr(bp, ';', static_cast<size_t>(bEnd - bp)));
                    const char* tokEnd = semi ? semi : bEnd;
                    const char* tp = bp;
                    int valid = 0;
                    float bx = 0.0f, by = 0.0f;
                    if (ParseInt(tp, tokEnd, valid) && ParseFloat(tp, tokEnd, bx) && ParseFloat(tp, tokEnd, by)) {
                        BoneJoint j;
                        if (valid != 0 && front) {
                            auto mp = MapProjectedPoint(bx, by, screenW, screenH, scaleX, scaleY, snap->mode);
                            j.valid = std::isfinite(mp.first) && std::isfinite(mp.second);
                            j.x = mp.first;
                            j.y = mp.second;
                        }
                        e.bones.push_back(j);
                    }
                    bp = semi ? (semi + 1) : bEnd;
                }
            }
        }

        snap->entities.push_back(std::move(e));
        cur = nextCur;
    }

    std::lock_guard<std::mutex> lock(gBridgeMtx);
    latestSnap_ = std::move(snap);
}

void PythonBridge::ReadLootData(float screenW, float screenH, float scaleX, float scaleY) {
    if (screenW <= 0.0f || screenH <= 0.0f) return;
    const std::string path = workDir_ + "/.loot_data.txt";
    struct stat st{};
    if (stat(path.c_str(), &st) != 0 || st.st_size <= 0 || st.st_size > 16384) return;
    static time_t lastSec = 0;
    static long lastNsec = 0;
    static off_t lastSize = -1;
    if (st.st_mtimespec.tv_sec == lastSec && st.st_mtimespec.tv_nsec == lastNsec &&
        st.st_size == lastSize) return;
    lastSec = st.st_mtimespec.tv_sec;
    lastNsec = st.st_mtimespec.tv_nsec;
    lastSize = st.st_size;

    std::string raw(static_cast<size_t>(st.st_size), '\0');
    std::FILE* file = std::fopen(path.c_str(), "rb");
    if (!file) return;
    const size_t got = std::fread(&raw[0], 1, raw.size(), file);
    std::fclose(file);
    if (got == 0) return;
    raw.resize(got);
    const char* cursor = raw.data();
    const char* end = cursor + raw.size();
    const char* nl = static_cast<const char*>(std::memchr(cursor, '\n', end - cursor));
    if (!nl) return;
    int mode = 0;
    if (!ParseInt(cursor, nl, mode)) return;
    auto snap = std::make_shared<LootSnapshot>();
    snap->timestampSec = SteadySeconds();
    cursor = nl + 1;
    while (cursor < end && snap->items.size() < 80) {
        const char* lineEnd = static_cast<const char*>(std::memchr(cursor, '\n', end - cursor));
        if (!lineEnd) lineEnd = end;
        const char* divider = static_cast<const char*>(std::memchr(cursor, '|', lineEnd - cursor));
        const char* p = cursor;
        LootItem item;
        float rawX = 0.0f, rawY = 0.0f;
        if (ParseInt(p, lineEnd, item.kind) && ParseFloat(p, lineEnd, rawX) &&
            ParseFloat(p, lineEnd, rawY) && ParseFloat(p, lineEnd, item.distance) &&
            ParseInt(p, lineEnd, item.propId) && item.kind >= 1 && item.kind <= 4 &&
            std::isfinite(rawX) && std::isfinite(rawY) && std::isfinite(item.distance) &&
            item.distance >= 0.0f && item.distance <= 600.0f) {
            if (divider && lineEnd > divider + 1) {
                item.name.assign(divider + 1, std::min<size_t>(lineEnd - divider - 1, 48));
            }
            const auto pt = MapProjectedPoint(rawX, rawY, screenW, screenH, scaleX, scaleY, mode);
            item.x = pt.first;
            item.y = pt.second;
            if (std::isfinite(item.x) && std::isfinite(item.y) &&
                item.x >= 0.0f && item.x <= screenW && item.y >= 0.0f && item.y <= screenH) {
                snap->items.push_back(item);
            }
        }
        cursor = lineEnd < end ? lineEnd + 1 : end;
    }
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    latestLoot_ = std::move(snap);
}

void PythonBridge::ReadBloodHits(float screenW, float screenH, float scaleX, float scaleY) {
    if (screenW <= 0.0f || screenH <= 0.0f) return;
    const std::string path = workDir_ + "/.blood_hits.txt";
    struct stat st{};
    if (stat(path.c_str(), &st) != 0 || st.st_size <= 0 || st.st_size > 8192) return;
    static time_t lastSec = 0;
    static long lastNsec = 0;
    static off_t lastSize = -1;
    if (st.st_mtimespec.tv_sec == lastSec && st.st_mtimespec.tv_nsec == lastNsec &&
        st.st_size == lastSize) return;
    lastSec = st.st_mtimespec.tv_sec;
    lastNsec = st.st_mtimespec.tv_nsec;
    lastSize = st.st_size;

    std::string raw(static_cast<size_t>(st.st_size), '\0');
    std::FILE* file = std::fopen(path.c_str(), "rb");
    if (!file) return;
    const size_t got = std::fread(&raw[0], 1, raw.size(), file);
    std::fclose(file);
    if (got == 0) return;
    raw.resize(got);

    std::vector<BloodHitEvent> fresh;
    const char* cursor = raw.data();
    const char* end = cursor + raw.size();
    int maxSeq = lastBloodHitSeq_;
    while (cursor < end && fresh.size() < 24) {
        const char* lineEnd = static_cast<const char*>(std::memchr(cursor, '\n', end - cursor));
        if (!lineEnd) lineEnd = end;
        const char* p = cursor;
        int seq = 0, mode = 0;
        float rawX = 0.0f, rawY = 0.0f, dist = 15.0f;
        if (ParseInt(p, lineEnd, seq) && ParseInt(p, lineEnd, mode) &&
            ParseFloat(p, lineEnd, rawX) && ParseFloat(p, lineEnd, rawY) &&
            ParseFloat(p, lineEnd, dist) && seq > lastBloodHitSeq_ &&
            std::isfinite(rawX) && std::isfinite(rawY) && std::isfinite(dist)) {
            const auto pt = MapProjectedPoint(rawX, rawY, screenW, screenH, scaleX, scaleY, mode);
            if (std::isfinite(pt.first) && std::isfinite(pt.second) &&
                pt.first >= 0.0f && pt.first <= screenW && pt.second >= 0.0f && pt.second <= screenH) {
                BloodHitEvent ev;
                ev.seq = seq;
                ev.x = pt.first;
                ev.y = pt.second;
                ev.distance = std::clamp(dist, 1.0f, 300.0f);
                fresh.push_back(ev);
                if (seq > maxSeq) maxSeq = seq;
            }
        }
        cursor = lineEnd < end ? lineEnd + 1 : end;
    }
    if (!fresh.empty()) {
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        lastBloodHitSeq_ = maxSeq;
        for (const auto& ev : fresh) {
            if (pendingBloodHits_.size() >= 32) pendingBloodHits_.erase(pendingBloodHits_.begin());
            pendingBloodHits_.push_back(ev);
        }
    }
}

void PythonBridge::DrainBloodHits(std::vector<BloodHitEvent>& out) {
    out.clear();
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    out.swap(pendingBloodHits_);
}

void PythonBridge::WriteLootSelection() {
    std::vector<int> selected;
    {
        std::lock_guard<std::mutex> lock(gBridgeMtx);
        if (lootSelectionFileReady_ && lootSelection_ == lootSelectionWritten_) return;
        selected = lootSelection_;
    }
    const std::string path = workDir_ + "/.loot_select.txt";
    const std::string temporary = path + ".new";
    std::FILE* file = std::fopen(temporary.c_str(), "wb");
    if (!file) return;
    size_t count = 0;
    for (int id : selected) {
        if (id <= 0 || count >= 512) continue;
        std::fprintf(file, "%d\n", id);
        ++count;
    }
    const bool written = std::ferror(file) == 0;
    std::fclose(file);
    if (!written || std::rename(temporary.c_str(), path.c_str()) != 0) return;
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    lootSelectionWritten_ = std::move(selected);
    lootSelectionFileReady_ = (lootSelection_ == lootSelectionWritten_);
}

void PythonBridge::ReadLootCatalog() {
    const std::string path = workDir_ + "/.loot_catalog.txt";
    struct stat st{};
    if (stat(path.c_str(), &st) != 0 || st.st_size <= 0 || st.st_size > 262144) return;
    static time_t lastSec = 0;
    static long lastNsec = 0;
    static off_t lastSize = -1;
    if (st.st_mtimespec.tv_sec == lastSec && st.st_mtimespec.tv_nsec == lastNsec &&
        st.st_size == lastSize) return;
    lastSec = st.st_mtimespec.tv_sec;
    lastNsec = st.st_mtimespec.tv_nsec;
    lastSize = st.st_size;
    std::string raw(static_cast<size_t>(st.st_size), '\0');
    std::FILE* file = std::fopen(path.c_str(), "rb");
    if (!file) return;
    const size_t got = std::fread(&raw[0], 1, raw.size(), file);
    std::fclose(file);
    if (got == 0) return;
    raw.resize(got);
    auto catalog = std::make_shared<LootCatalog>();
    const char* cursor = raw.data();
    const char* end = cursor + raw.size();
    while (cursor < end && catalog->items.size() < 512) {
        const char* lineEnd = static_cast<const char*>(std::memchr(cursor, '\n', end - cursor));
        if (!lineEnd) lineEnd = end;
        const char* divider = static_cast<const char*>(std::memchr(cursor, '|', lineEnd - cursor));
        const char* p = cursor;
        LootCatalogItem item;
        if (divider && ParseInt(p, divider, item.kind) && ParseInt(p, divider, item.propId) &&
            item.kind >= 1 && item.kind <= 4 && item.propId > 0 &&
            lineEnd > divider + 1) {
            item.name.assign(divider + 1, std::min<size_t>(lineEnd - divider - 1, 48));
            catalog->items.push_back(std::move(item));
        }
        cursor = lineEnd < end ? lineEnd + 1 : end;
    }
    std::lock_guard<std::mutex> lock(gBridgeMtx);
    lootCatalog_ = std::move(catalog);
}

void PythonBridge::WorkerLoop() {
    double lastLootReadSec = 0.0;
    double lastCatalogReadSec = 0.0;
    while (true) {
        float w = 0.0f, h = 0.0f, sx = 1.0f, sy = 1.0f;
        {
            std::lock_guard<std::mutex> lock(gBridgeMtx);
            if (!running_) break;
            w = screenW_;
            h = screenH_;
            sx = scaleX_;
            sy = scaleY_;
        }

        if (!KeyAuth::IsAuthorized()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(250));
            continue;
        }

        if (!injected_) {
            injected_ = BootstrapSupportScript();
            if (!injected_) {
                std::this_thread::sleep_for(std::chrono::milliseconds(400));
                continue;
            }
        }

        WriteAimConfig(GetConfig(), w, h, sx, sy);
        WriteLootSelection();
        ReadSurfaceData(w, h, sx, sy);
        const double now = SteadySeconds();
        ReadLootData(w, h, sx, sy);
        if (now - lastCatalogReadSec >= 0.5) {
            lastCatalogReadSec = now;
            ReadLootCatalog();
        }

        const bool inMatch = (GetLatestSnapshot() != nullptr);
        std::this_thread::sleep_for(std::chrono::milliseconds(inMatch ? 8 : 100));
    }
}

} // namespace Poseidon
