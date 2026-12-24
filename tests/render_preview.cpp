// Dev tool: software-rasterises ui::Draw() output to PPM files so the layout can be inspected
// without a device. Not part of the app. See tests/run_preview.sh.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "imgui.h"
#include "ui/MenuUi.h"
#include "ui/Theme.h"
#include "ui/UiModel.h"

struct Image {
    int w, h;
    std::vector<float> rgb;   // linear 0..1, 3 per pixel
    Image(int w_, int h_) : w(w_), h(h_), rgb(static_cast<std::size_t>(w_) * h_ * 3, 0.f) {
        for (int i = 0; i < w * h; ++i) { rgb[i*3] = 0.033f; rgb[i*3+1] = 0.033f; rgb[i*3+2] = 0.040f; }
    }
};

static void Raster(Image& img, const ImDrawData* dd, const unsigned char* tex, int tw, int th, float scale) {
    for (int n = 0; n < dd->CmdListsCount; ++n) {
        const ImDrawList* dl = dd->CmdLists[n];
        for (const ImDrawCmd& cmd : dl->CmdBuffer) {
            const int cx0 = std::max(0, (int)(cmd.ClipRect.x * scale)), cy0 = std::max(0, (int)(cmd.ClipRect.y * scale));
            const int cx1 = std::min(img.w, (int)std::ceil(cmd.ClipRect.z * scale)), cy1 = std::min(img.h, (int)std::ceil(cmd.ClipRect.w * scale));
            for (unsigned i = 0; i + 2 < cmd.ElemCount; i += 3) {
                const ImDrawVert* v[3];
                for (int k = 0; k < 3; ++k) v[k] = &dl->VtxBuffer[dl->IdxBuffer[cmd.IdxOffset + i + k] + cmd.VtxOffset];
                float x[3], y[3];
                for (int k = 0; k < 3; ++k) { x[k] = v[k]->pos.x * scale; y[k] = v[k]->pos.y * scale; }
                const float area = (x[1]-x[0])*(y[2]-y[0]) - (x[2]-x[0])*(y[1]-y[0]);
                if (std::fabs(area) < 1e-6f) continue;
                const int bx0 = std::max(cx0, (int)std::floor(std::min({x[0],x[1],x[2]})));
                const int bx1 = std::min(cx1, (int)std::ceil(std::max({x[0],x[1],x[2]})));
                const int by0 = std::max(cy0, (int)std::floor(std::min({y[0],y[1],y[2]})));
                const int by1 = std::min(cy1, (int)std::ceil(std::max({y[0],y[1],y[2]})));
                for (int py = by0; py < by1; ++py) for (int px = bx0; px < bx1; ++px) {
                    const float fx = px + 0.5f, fy = py + 0.5f;
                    const float w0 = ((x[1]-fx)*(y[2]-fy) - (x[2]-fx)*(y[1]-fy)) / area;
                    const float w1 = ((x[2]-fx)*(y[0]-fy) - (x[0]-fx)*(y[2]-fy)) / area;
                    const float w2 = 1.f - w0 - w1;
                    if (w0 < -1e-4f || w1 < -1e-4f || w2 < -1e-4f) continue;
                    const float u = w0*v[0]->uv.x + w1*v[1]->uv.x + w2*v[2]->uv.x;
                    const float vv = w0*v[0]->uv.y + w1*v[1]->uv.y + w2*v[2]->uv.y;
                    const int tx = std::min(tw-1, std::max(0, (int)(u * tw))), ty = std::min(th-1, std::max(0, (int)(vv * th)));
                    const float ta = tex[(ty*tw + tx)*4 + 3] / 255.f;
                    float c[4];
                    for (int ch = 0; ch < 4; ++ch) {
                        const int shift = ch * 8;
                        c[ch] = (w0*((v[0]->col >> shift) & 0xFF) + w1*((v[1]->col >> shift) & 0xFF) + w2*((v[2]->col >> shift) & 0xFF)) / 255.f;
                    }
                    const float a = c[3] * ta;
                    float* d = &img.rgb[(static_cast<std::size_t>(py) * img.w + px) * 3];
                    d[0] = d[0]*(1-a) + c[0]*a; d[1] = d[1]*(1-a) + c[1]*a; d[2] = d[2]*(1-a) + c[2]*a;
                }
            }
        }
    }
}

static void Save(const Image& img, const std::string& path) {
    std::FILE* f = std::fopen(path.c_str(), "wb");
    std::fprintf(f, "P6\n%d %d\n255\n", img.w, img.h);
    for (std::size_t i = 0; i < img.rgb.size(); ++i) { unsigned char b = (unsigned char)std::lround(std::min(1.f, std::max(0.f, img.rgb[i])) * 255.f); std::fwrite(&b, 1, 1, f); }
    std::fclose(f);
}

struct Case { const char* name; float w, h; ui::Insets safe; float kb; ui::Tab tab; bool focusField; };

int main(int argc, char** argv) {
    const char* reg = argc > 1 ? argv[1] : nullptr;
    const char* bold = argc > 2 ? argv[2] : nullptr;
    const std::string outDir = argc > 3 ? argv[3] : ".";
    const float scale = 2.f;
    const Case cases[] = {
        {"portrait", 390.f, 844.f, {47.f, 0.f, 34.f, 0.f}, 0.f, ui::Tab::Aimbot, false},
        {"landscape", 844.f, 390.f, {0.f, 59.f, 21.f, 59.f}, 0.f, ui::Tab::Aimbot, false},
        {"portrait_visuals", 390.f, 844.f, {47.f, 0.f, 34.f, 0.f}, 0.f, ui::Tab::Visuals, false},
        {"landscape_settings", 844.f, 390.f, {0.f, 59.f, 21.f, 59.f}, 0.f, ui::Tab::Settings, false},
        {"ipad_landscape", 1194.f, 834.f, {24.f, 0.f, 20.f, 0.f}, 0.f, ui::Tab::Aimbot, false},
        {"ipad_portrait", 834.f, 1194.f, {24.f, 0.f, 20.f, 0.f}, 0.f, ui::Tab::Aimbot, false},
    };
    for (const Case& cs : cases) {
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        ui::LoadFonts(io, scale, reg, bold);
        ui::ApplyStyle();
        unsigned char* px = nullptr; int tw = 0, th = 0;
        io.Fonts->GetTexDataAsRGBA32(&px, &tw, &th);
        io.Fonts->SetTexID(reinterpret_cast<ImTextureID>(static_cast<intptr_t>(1)));
        io.DisplaySize = ImVec2(cs.w, cs.h);
        io.DisplayFramebufferScale = ImVec2(scale, scale);
        io.DeltaTime = 1.f / 60.f;

        ui::UiModel model; model.tab = cs.tab;
        ui::LogBuffer log;
        log.Add("[ok] metal device: Apple GPU");
        log.Add("[ok] fonts: JetBrains Mono");
        log.Add("[ok] display 844x390 @3.0x");
        auto step = [&](float dy) {
            ui::Frame().in.safeArea = cs.safe; ui::Frame().in.keyboardHeight = cs.kb; ui::Frame().in.scrollDeltaY = dy;
            ImGui::NewFrame(); ui::Draw(model, log); ImGui::Render();
        };
        for (int i = 0; i < 20; ++i) step(0.f);
        step(0.f);
        Image img(static_cast<int>(cs.w * scale), static_cast<int>(cs.h * scale));
        Raster(img, ImGui::GetDrawData(), px, tw, th, scale);
        Save(img, outDir + "/" + cs.name + ".ppm");
        ImGui::DestroyContext();
    }
    return 0;
}
