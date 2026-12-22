// CME_GUI.cpp
// Color model preview: the full image on the left (large) and the three channels
// on the right, each with its own slider.
// The views are the editor buffers: temp_img, ch0, ch1, ch2.
#include "CME_GUI.h"
#include <GLFW/glfw3.h>
#include <cstdint>

#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

static GLuint g_tex[4] = {0};           // 0 = full image, 1..3 = channels
static bool   g_dirty = true;            // true = upload the pixels again
static int    g_offset[3] = {0, 0, 0};   // slider values

// Sends the pixels to the GPU.
static void Upload(GLuint& tex, const unsigned char* pixels, int w, int h)
{
    if (!tex) glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glBindTexture(GL_TEXTURE_2D, 0);
}

// Draws texture g_tex[content] fitted and centered inside box.
static void DrawView(int content, ImVec2 box, float aspect)
{
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    ImGui::Dummy(box);   // reserve the space

    ImVec2 size(box.x, box.x / aspect);
    if (size.y > box.y) size = ImVec2(box.y * aspect, box.y);
    if (size.x < 1.0f || size.y < 1.0f) return;

    const ImVec2 a(pos.x + (box.x - size.x) * 0.5f, pos.y + (box.y - size.y) * 0.5f);
    const ImVec2 b(a.x + size.x, a.y + size.y);
    ImGui::GetWindowDrawList()->AddImage((ImTextureID)(intptr_t)g_tex[content], a, b);
}

// Slider of channel c (0..2); moving it edits that channel in the editor.
static void DrawSlider(int c, cmodel_editor& editor, cme::ColorModel m, float width)
{
    static const char* names[cme::COLOR_MODEL_COUNT][3] = {
        {"R", "G", "B"}, {"Y", "U", "V"}, {"H", "S", "V"}, {"L", "C", "H"}, {"L", "a", "b"}
    };
    ImGui::SetNextItemWidth(width * 0.6f);
    if (ImGui::SliderInt(names[m][c], &g_offset[c], -255, 255)) {
        if (c == 0) editor.edit_ch0(g_offset[c]);
        if (c == 1) editor.edit_ch1(g_offset[c]);
        if (c == 2) editor.edit_ch2(g_offset[c]);
        g_dirty = true;   // upload the buffers again
    }
}

void DrawCmcPreview(cmodel_editor& editor, cme::ColorModel m, ImVec2 area)
{
    const int width = editor.width, height = editor.height;
    if (!editor.temp_img || width <= 0 || height <= 0) {
        ImGui::TextUnformatted("No image");
        return;
    }
    if (g_dirty) {
        const unsigned char* views[4] = {editor.temp_img, editor.ch0, editor.ch1, editor.ch2};
        for (int i = 0; i < 4; ++i) Upload(g_tex[i], views[i], width, height);
        g_dirty = false;
    }

    const float aspect = (float)width / height;
    const float mainW = area.x * 0.70f;
    const float sideW = area.x - mainW - ImGui::GetStyle().ItemSpacing.x;

    // Full image.
    ImGui::BeginChild("CmcMain", ImVec2(mainW, area.y), true);
    DrawView(0, ImGui::GetContentRegionAvail(), aspect);
    ImGui::EndChild();

    ImGui::SameLine();

    // The three channels, each with its slider.
    ImGui::BeginChild("CmcSide", ImVec2(sideW, area.y), true);
    const float w = ImGui::GetContentRegionAvail().x;
    for (int c = 0; c < 3; ++c) {
        ImGui::PushID(c);
        DrawView(c + 1, ImVec2(w, w / aspect), aspect);
        DrawSlider(c, editor, m, w);
        ImGui::Spacing();
        ImGui::PopID();
    }
    ImGui::EndChild();
}

void InvalidateCmcCache()
{
    for (int& v : g_offset) v = 0;
    g_dirty = true;
}

const char* ColorModelName(cme::ColorModel m)
{
    static const char* names[cme::COLOR_MODEL_COUNT] = {"RGB", "YUV", "HSV", "OKLCH", "LAB"};
    return (m >= 0 && m < cme::COLOR_MODEL_COUNT) ? names[m] : "?";
}
