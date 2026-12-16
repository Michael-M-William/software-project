// CME_GUI.cpp
#include "CME_GUI.h"
#include "imgui.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstdint>
#include <vector>

using cme::ColorModel;
using cme::COLOR_MODEL_COUNT;

#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

static const char* kModelNames[COLOR_MODEL_COUNT] = {
    "RGB", "YUV", "HSV", "CMYK", "OKLCH", "LAB"
};

static const char* kChannelNames[COLOR_MODEL_COUNT][3] = {
    {"R", "G", "B"}, {"Y", "U", "V"}, {"H", "S", "V"},
    {"C", "M", "Y"}, {"L", "C", "H"}, {"L", "a", "b"}
};

// ---------------- GL texture helpers ----------------

struct PreviewTexture {
    GLuint id = 0;
    int width = 0;
    int height = 0;
};

static void FreePreviewTexture(PreviewTexture& tex)
{
    if (tex.id != 0) {
        glDeleteTextures(1, &tex.id);
        tex.id = 0;
    }
    tex.width = 0;
    tex.height = 0;
}

static void UploadRGBA(PreviewTexture& tex, const unsigned char* px, int w, int h)
{
    FreePreviewTexture(tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glGenTextures(1, &tex.id);
    glBindTexture(GL_TEXTURE_2D, tex.id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
    glBindTexture(GL_TEXTURE_2D, 0);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

    tex.width  = w;
    tex.height = h;
}

// ---------------- Source buffer ----------------

// الصورة جاية جاهزة من cmodel_changer، فبننسخها كما هي بدون أي حسابات
static bool BuildModelBuffer(const RawImageInput& src, std::vector<unsigned char>& out)
{
    if (!src.pixels || src.width <= 0 || src.height <= 0 || src.channels != 4) return false;

    const size_t n = (size_t)src.width * (size_t)src.height;
    out.resize(n * 4);
    std::copy(src.pixels, src.pixels + n * 4, out.begin());
    return true;
}

// ---------------- Preview cache ----------------

struct CmcPanelCache {
    PreviewTexture main;
    PreviewTexture ch[3];
    int model = -1;
    const unsigned char* srcPtr = nullptr;
    int w = 0, h = 0, chans = 0;
};

static CmcPanelCache g_panel;
static bool          g_panelDirty = true;   // بيتعلّم true لما الصورة تتغير

static void ResetPanelCache()
{
    FreePreviewTexture(g_panel.main);
    for (auto& t : g_panel.ch) FreePreviewTexture(t);
    g_panel.model  = -1;
    g_panel.srcPtr = nullptr;
    g_panel.w = g_panel.h = g_panel.chans = 0;
}

// يطلع قناة واحدة بس (الباقي صفر) عشان تتعرض بلون القناة
static void BuildChannelBuffer(const std::vector<unsigned char>& rgba, int c,
                               int w, int h, std::vector<unsigned char>& out)
{
    const size_t n = (size_t)w * (size_t)h;
    out.assign(n * 4, 0);
    for (size_t p = 0; p < n; ++p) {
        out[p * 4 + c] = rgba[p * 4 + c];
        out[p * 4 + 3] = 255;
    }
}

static void EnsurePanel(const RawImageInput& src, ColorModel m)
{
    const bool same = g_panel.model == (int)m &&
                      g_panel.srcPtr == src.pixels &&
                      g_panel.w == src.width && g_panel.h == src.height &&
                      g_panel.chans == src.channels;

    if (same && !g_panelDirty && g_panel.main.id != 0) return;

    ResetPanelCache();

    std::vector<unsigned char> model_rgba;
    if (!BuildModelBuffer(src, model_rgba)) return;

    UploadRGBA(g_panel.main, model_rgba.data(), src.width, src.height);

    std::vector<unsigned char> chan;
    for (int c = 0; c < 3; ++c) {
        BuildChannelBuffer(model_rgba, c, src.width, src.height, chan);
        UploadRGBA(g_panel.ch[c], chan.data(), src.width, src.height);
    }

    g_panel.model  = (int)m;
    g_panel.srcPtr = src.pixels;
    g_panel.w      = src.width;
    g_panel.h      = src.height;
    g_panel.chans  = src.channels;
    g_panelDirty   = false;
}

// ---------------- Drawing helpers ----------------

// يرسم الصورة متوسطة داخل المربع بنفس نسبة الأبعاد
static void DrawTextureFit(const PreviewTexture& t, ImVec2 box)
{
    if (t.id == 0 || t.width <= 0 || t.height <= 0 || box.x <= 0.0f || box.y <= 0.0f) return;

    float aspect = (float)t.width / (float)t.height;
    ImVec2 size(box.x, box.x / aspect);
    if (size.y > box.y) {
        size.y = box.y;
        size.x = box.y * aspect;
    }

    ImVec2 start = ImGui::GetCursorPos();
    ImGui::SetCursorPos(ImVec2(start.x + (box.x - size.x) * 0.5f,
                               start.y + (box.y - size.y) * 0.5f));
    ImGui::Image((ImTextureID)(intptr_t)t.id, size);
    ImGui::SetCursorPos(ImVec2(start.x, start.y + box.y));
}

// ---------------- Public API ----------------

// 0 = الصورة كاملة بالموديل، 1..3 = القناة المختارة
static int g_view      = 0;
static int g_viewModel = -1;

// المعاينة: الصورة الكبيرة يسار (70%) + القنوات الثلاثة عمودياً يمين (قابلة للتمرير)
// الضغط على قناة يعرضها في الصورة الكبيرة، والضغط عليها تاني يرجع للصورة الكاملة
void DrawCmcPreview(const RawImageInput& src, ColorModel m, ImVec2 area)
{
    if (!src.pixels || src.width <= 0 || src.height <= 0) {
        ImGui::TextUnformatted("No image");
        return;
    }

    EnsurePanel(src, m);
    if (g_panel.main.id == 0) {
        ImGui::TextUnformatted("Failed to build preview");
        return;
    }

    // لما يتغير الموديل نرجع للصورة الكاملة
    if (g_viewModel != (int)m) {
        g_view      = 0;
        g_viewModel = (int)m;
    }

    const ImGuiStyle& st = ImGui::GetStyle();
    const float mainW = area.x * 0.70f;
    const float sideW = area.x - mainW - st.ItemSpacing.x;

    // الصورة الكبيرة: الكاملة أو القناة المختارة
    ImGui::BeginChild("CmcMainPane", ImVec2(mainW, area.y), true);
    {
        const PreviewTexture& shown = (g_view == 0) ? g_panel.main : g_panel.ch[g_view - 1];
        DrawTextureFit(shown, ImGui::GetContentRegionAvail());
    }
    ImGui::EndChild();

    ImGui::SameLine();

    // القنوات الثلاثة: كل واحدة زرار
    ImGui::BeginChild("CmcChannelsPane", ImVec2(sideW, area.y), true);
    {
        const float w = ImGui::GetContentRegionAvail().x;

        for (int c = 0; c < 3; ++c) {
            ImGui::PushID(c);

            const PreviewTexture& t = g_panel.ch[c];
            const float h = (t.width > 0) ? w * (float)t.height / (float)t.width : 100.0f;

            if (ImGui::ImageButton("ch", (ImTextureID)(intptr_t)t.id, ImVec2(w, h))) {
                g_view = (g_view == c + 1) ? 0 : c + 1;
            }

            // إطار أخضر حوالين القناة المختارة
            if (g_view == c + 1) {
                ImVec2 mn = ImGui::GetItemRectMin();
                ImVec2 mx = ImGui::GetItemRectMax();
                ImGui::GetWindowDrawList()->AddRect(mn, mx, IM_COL32(110, 210, 35, 255), 0.0f, 0, 3.0f);
            }

            ImGui::Text("%s (ch%d)", kChannelNames[(int)m][c], c);
            ImGui::Spacing();
            ImGui::PopID();
        }
    }
    ImGui::EndChild();
}

const char* ColorModelName(ColorModel m)
{
    return (m >= 0 && m < COLOR_MODEL_COUNT) ? kModelNames[m] : "?";
}

// لازم تتنادى عند فتح صورة جديدة، وبعد أي تعديل على البكسلات
void InvalidateCmcCache()
{
    ResetPanelCache();
    g_panelDirty = true;
}