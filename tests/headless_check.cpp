// Host-side check of the UI layer: pure functions plus a fuzzed headless run of ui::Draw()
// against Dear ImGui with no rendering backend. ImGui's own IM_ASSERTs (Begin/End mismatch,
// ID misuse, bad cursor use) fire here if the layout code misuses the API.
//
// Build (Linux/macOS) from the project root, IMGUI = path to an imgui v1.90.9 checkout:
//   see tests/run_headless.sh
//

#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <limits>

#include "imgui.h"
#include "ui/FrameStats.h"
#include "ui/MenuUi.h"
#include "ui/Theme.h"
#include "ui/UiModel.h"

static int g_fail = 0;
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond);      \
            ++g_fail;                                                        \
        }                                                                    \
    } while (0)

static bool Near(float a, float b) { return std::fabs(a - b) < 1e-4f; }

static void TestPure() {
    {
        const float s[] = {10.f, 20.f, 30.f};
        const ui::FrameStats st = ui::ComputeFrameStats(s, 3);
        CHECK(st.valid == 3 && Near(st.avg, 20.f) && Near(st.min, 10.f) && Near(st.max, 30.f));
    }
    {
        const float nan = std::numeric_limits<float>::quiet_NaN();
        const float inf = std::numeric_limits<float>::infinity();
        const float s[] = {nan, 5.f, inf, -1.f, 7.f};
        const ui::FrameStats st = ui::ComputeFrameStats(s, 5);
        CHECK(st.valid == 2 && Near(st.avg, 6.f) && Near(st.min, 5.f) && Near(st.max, 7.f));
    }
    {
        CHECK(ui::ComputeFrameStats(nullptr, 3).valid == 0);
        const float s[] = {1.f};
        CHECK(ui::ComputeFrameStats(s, 0).valid == 0);
    }
    {
        ui::UiModel m;
        for (int i = 0; i < ui::UiModel::kFrameHistory + 30; ++i) m.PushFrameMs(static_cast<float>(i));
        float out[ui::UiModel::kFrameHistory];
        const int n = m.Linearize(out);
        CHECK(n == ui::UiModel::kFrameHistory);
        CHECK(Near(out[0], 30.f));
        CHECK(Near(out[n - 1], static_cast<float>(ui::UiModel::kFrameHistory + 29)));
        for (int i = 1; i < n; ++i) CHECK(out[i] > out[i - 1]);
    }
    {
        ui::UiModel m;
        for (int i = 0; i < 5; ++i) m.PushFrameMs(static_cast<float>(i + 1));
        float out[ui::UiModel::kFrameHistory];
        CHECK(m.Linearize(out) == 5 && Near(out[0], 1.f) && Near(out[4], 5.f));
    }
}

struct Screen { float w, h; ui::Insets safe; float kb; };

static void RunScreen(const Screen& sc, float scale) {
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    ui::LoadFonts(io, scale, nullptr, nullptr);   // ImGui fallback font path
    ui::ApplyStyle();
    unsigned char* px = nullptr;
    int fw = 0, fh = 0;
    io.Fonts->GetTexDataAsRGBA32(&px, &fw, &fh);
    io.Fonts->SetTexID(reinterpret_cast<ImTextureID>(static_cast<intptr_t>(1)));
    CHECK(px != nullptr && fw > 0 && fh > 0);

    io.DisplaySize = ImVec2(sc.w, sc.h);
    io.DisplayFramebufferScale = ImVec2(scale, scale);
    io.DeltaTime = 1.f / 60.f;

    ui::UiModel model;
    ui::LogBuffer log;
    log.Add("[ok] metal device: test");
    log.Add("[warn] fonts: fallback");
    log.Add("[ok] display ready");

    int frame = 0;
    int qualityTick = 0;
    auto step = [&](float scrollDy) {
        ui::Frame().in.safeArea = sc.safe;
        ui::Frame().in.keyboardHeight = sc.kb;
        ui::Frame().in.scrollDeltaY = scrollDy;
        ui::Frame().in.lowQuality = (qualityTick++ / 40) % 2 == 1;   // flip the cheap-geometry switch mid-run
        ImGui::NewFrame();
        ui::Draw(model, log);
        ImGui::Render();
        ++frame;
    };

    for (int i = 0; i < 6; ++i) step(0.f);
    CHECK(ImGui::GetDrawData()->TotalVtxCount > 0);

    // scroll up and down, past both edges
    for (int i = 0; i < 40; ++i) step(-14.f);
    for (int i = 0; i < 60; ++i) step(14.f);
    CHECK(ui::Frame().out.atTop);

    // tap a grid of points on every tab; text fields get activated, sliders dragged
    const ui::Tab tabs[] = {ui::Tab::Aimbot, ui::Tab::Visuals, ui::Tab::Settings};
    for (ui::Tab t : tabs) {
        model.tab = t;
        for (float y = 6.f; y < sc.h; y += 17.f) {
            for (float x = 6.f; x < sc.w; x += 19.f) {
                io.AddMousePosEvent(x, y);
                step(0.f);
                io.AddMouseButtonEvent(0, true);
                step(0.f);
                io.AddMousePosEvent(x + 40.f, y);   // drag, hits slider path
                step(0.f);
                io.AddMouseButtonEvent(0, false);
                step(0.f);
                if (io.WantTextInput) io.AddInputCharactersUTF8("ab");
                step(0.f);
            }
        }
    }
    // nothing the fuzzing touched may leave the model out of range
    CHECK(model.silentDistance >= 0.f && model.silentDistance <= 200.f);
    CHECK(model.fov >= 0.f && model.fov <= 600.f);
    CHECK(model.aimRange >= 0.f && model.aimRange <= 1000.f);
    CHECK(model.aimAssist >= 0.f && model.aimAssist <= 100.f);
    CHECK(model.triggerMode >= 0 && model.triggerMode < 4);
    CHECK(model.targetBone >= 0 && model.targetBone < 4);
    CHECK(static_cast<int>(model.tab) >= 0 && static_cast<int>(model.tab) <= 2);

    ImGui::DestroyContext();
    std::printf("  %4.0fx%-4.0f @%.0fx kb=%.0f : %d frames ok\n", sc.w, sc.h, scale, sc.kb, frame);
}

int main() {
    TestPure();

    const Screen screens[] = {
        {844.f, 390.f, {0.f, 59.f, 21.f, 59.f}, 0.f},     // phone landscape with notch insets
        {844.f, 390.f, {0.f, 59.f, 21.f, 59.f}, 190.f},   // same, keyboard up
        {390.f, 844.f, {47.f, 0.f, 34.f, 0.f}, 0.f},      // phone portrait
        {667.f, 375.f, {0.f, 0.f, 0.f, 0.f}, 0.f},        // small phone landscape, no insets
        {1180.f, 820.f, {24.f, 0.f, 20.f, 0.f}, 0.f},     // tablet landscape
        {820.f, 1180.f, {24.f, 0.f, 20.f, 0.f}, 0.f},     // tablet portrait
        {1366.f, 1024.f, {24.f, 0.f, 20.f, 0.f}, 0.f},    // large tablet: columns are capped and centred
        {507.f, 768.f, {24.f, 0.f, 20.f, 0.f}, 0.f},      // tablet split view
    };
    for (const Screen& s : screens) RunScreen(s, 3.f);

    std::printf(g_fail == 0 ? "ALL CHECKS PASSED\n" : "%d CHECK(S) FAILED\n", g_fail);
    return g_fail == 0 ? 0 : 1;
}
