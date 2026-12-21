// CME_GUI.cpp
#include "CME_GUI.h"
#include "imgui.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstdint>
#include <vector>
#include <cstdio>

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

// ---------------- Channel offsets (sliders) ----------------

int g_cmcOffset[3] = {0, 0, 0};

static inline unsigned char ClampAdd(unsigned char v, int off)
{
    int r = (int)v + off;
    return (unsigned char)(r < 0 ? 0 : (r > 255 ? 255 : r));
}

bool CmcHasOffsets()
{
    return g_cmcOffset[0] != 0 || g_cmcOffset[1] != 0 || g_cmcOffset[2] != 0;
}

void ApplyCmcOffsets(unsigned char* rgba, int pixelCount)
{
    if (!rgba || !CmcHasOffsets()) return;
    for (int p = 0; p < pixelCount; ++p)
        for (int c = 0; c < 3; ++c)
            rgba[p * 4 + c] = ClampAdd(rgba[p * 4 + c], g_cmcOffset[c]);
}

// ---------------- Source buffer ----------------

// الصورة جاية جاهزة من cmodel_changer، فبننسخها كما هي بدون أي حسابات
static bool BuildModelBuffer(const RawImageInput& src, std::vector<unsigned char>& out)
{
    if (!src.pixels || src.width <= 0 || src.height <= 0 || src.channels != 4) return false;

    const size_t n = (size_t)src.width * (size_t)src.height;
    out.resize(n * 4);
    std::copy(src.pixels, src.pixels + n * 4, out.begin());
    ApplyCmcOffsets(out.data(), (int)n);   // قيم الـ sliders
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

// الأربع صور ثابتين في أماكنهم: slot 0 = الكبيرة، slot 1..3 = اليمين
// المحتوى: 0 = الصورة كاملة، 1..3 = القناة (0..2)
// الضغط على صورة يمين بيبدّلها مع الكبيرة
static int g_slot[4]   = {0, 1, 2, 3};
static int g_viewModel = -1;

static void ResetViewState()
{
    for (int i = 0; i < 4; ++i) g_slot[i] = i;
    g_cmcOffset[0] = g_cmcOffset[1] = g_cmcOffset[2] = 0;
}

static const PreviewTexture& TexOfContent(int content)
{
    return (content == 0) ? g_panel.main : g_panel.ch[content - 1];
}

// slider لقناة واحدة (بيعلّم الـ cache عشان الصور تتعاد)
static void DrawChannelSlider(int c, ColorModel m, float width)
{
    ImGui::PushID(100 + c);
    ImGui::SetNextItemWidth(width);
    if (ImGui::SliderInt(kChannelNames[(int)m][c], &g_cmcOffset[c], -255, 255))
        g_panelDirty = true;
    ImGui::PopID();
}

// المعاينة: الصورة الكبيرة يسار (70%) + 3 صور يمين (قابلة للتمرير)
// الضغط على صورة يمين بيبدّلها مع الكبيرة (والضغط تاني يرجّعها)
// كل channel ليه slider بيغيّر قيمته
void DrawCmcPreview(const RawImageInput& src, ColorModel m, ImVec2 area)
{
    if (!src.pixels || src.width <= 0 || src.height <= 0) {
        ImGui::TextUnformatted("No image");
        return;
    }

    // لما يتغير الموديل نرجّع الأماكن والـ sliders للأصل
    if (g_viewModel != (int)m) {
        ResetViewState();
        g_viewModel = (int)m;
        g_panelDirty = true;
    }

    EnsurePanel(src, m);
    if (g_panel.main.id == 0) {
        ImGui::TextUnformatted("Failed to build preview");
        return;
    }

    const ImGuiStyle& st = ImGui::GetStyle();
    const float mainW = area.x * 0.70f;
    const float sideW = area.x - mainW - st.ItemSpacing.x;
    const float sliderH = ImGui::GetFrameHeightWithSpacing();

    // الصورة الكبيرة (slot 0)
    ImGui::BeginChild("CmcMainPane", ImVec2(mainW, area.y), true);
    {
        const int content = g_slot[0];
        ImVec2 box = ImGui::GetContentRegionAvail();
        if (content != 0) box.y -= sliderH;          // مكان الـ slider
        DrawTextureFit(TexOfContent(content), box);
        if (content != 0)
            DrawChannelSlider(content - 1, m, box.x * 0.6f);
    }
    ImGui::EndChild();

    ImGui::SameLine();

    // الصور التلاتة اليمين (slot 1..3)
    ImGui::BeginChild("CmcChannelsPane", ImVec2(sideW, area.y), true);
    {
        const float w = ImGui::GetContentRegionAvail().x;

        for (int s = 1; s <= 3; ++s) {
            ImGui::PushID(s);

            const int content = g_slot[s];
            const PreviewTexture& t = TexOfContent(content);
            const float h = (t.width > 0) ? w * (float)t.height / (float)t.width : 100.0f;

            if (ImGui::ImageButton("slot", (ImTextureID)(intptr_t)t.id, ImVec2(w, h))) {
                std::swap(g_slot[0], g_slot[s]);     // تبديل مع الكبيرة
            }

            if (content == 0)
                ImGui::TextUnformatted("Full image");
            else
                DrawChannelSlider(content - 1, m, w * 0.6f);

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
    ResetViewState();
    g_panelDirty = true;
}