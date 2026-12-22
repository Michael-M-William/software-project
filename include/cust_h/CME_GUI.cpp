// CME_GUI.cpp
// Color model preview: one large view and three side views, with a slider per channel.
// The views are the editor buffers: temp_img, ch0, ch1, ch2.
#include "CME_GUI.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstdint>
#include <utility>

#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

static GLuint g_tex[4] = {0};           // one texture per view content
static bool   g_dirty = true;            // true = upload the pixels again
static int    g_offset[3] = {0, 0, 0};   // slider values
static int    g_slot[4] = {0, 1, 2, 3};  // slot 0 = large view; content 0 = full, 1..3 = channel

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

// Draws one view fitted and centered inside box. Returns true if clicked.
static bool DrawView(int content, ImVec2 box, float aspect)
{
    ImVec2 size(box.x, box.x / aspect);
    if (size.y > box.y) size = ImVec2(box.y * aspect, box.y);
    if (size.x < 1.0f || size.y < 1.0f) return false;

    const ImVec2 pos = ImGui::GetCursorScreenPos();
    const bool clicked = ImGui::InvisibleButton("view", box);
    const ImVec2 a(pos.x + (box.x - size.x) * 0.5f, pos.y + (box.y - size.y) * 0.5f);
    const ImVec2 b(a.x + size.x, a.y + size.y);

    ImGui::GetWindowDrawList()->AddImage((ImTextureID)(intptr_t)g_tex[content], a, b);
    return clicked;
}

// Slider under a channel view, or a caption under the full image.
static void DrawControl(int content, cmodel_editor& editor, cme::ColorModel m, float width)
{
    static const char* names[cme::COLOR_MODEL_COUNT][3] = {
        {"R", "G", "B"}, {"Y", "U", "V"}, {"H", "S", "V"}, {"L", "C", "H"}, {"L", "a", "b"}
    };
    if (content == 0) {
        ImGui::TextUnformatted("Full image");
        return;
    }
    const int c = content - 1;
    ImGui::SetNextItemWidth(width * 0.6f);
    int& value = g_offset[c];
    if (ImGui::SliderInt(names[m][c], &value, -255, 255)) {
        if (c == 0) editor.edit_ch0(value);
        if (c == 1) editor.edit_ch1(value);
        if (c == 2) editor.edit_ch2(value);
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

    // Large view (slot 0).
    ImGui::BeginChild("CmcMain", ImVec2(mainW, area.y), true);
    ImVec2 box = ImGui::GetContentRegionAvail();
    box.y -= ImGui::GetFrameHeightWithSpacing();   // room for the slider
    DrawView(g_slot[0], box, aspect);
    DrawControl(g_slot[0], editor, m, box.x);
    ImGui::EndChild();

    ImGui::SameLine();

    // Side views (slots 1..3). Clicking one swaps it with the large view.
    ImGui::BeginChild("CmcSide", ImVec2(sideW, area.y), true);
    const float w = ImGui::GetContentRegionAvail().x;
    for (int s = 1; s <= 3; ++s) {
        ImGui::PushID(s);
        if (DrawView(g_slot[s], ImVec2(w, w / aspect), aspect))
            std::swap(g_slot[0], g_slot[s]);
        DrawControl(g_slot[s], editor, m, w);
        ImGui::Spacing();
        ImGui::PopID();
    }
    ImGui::EndChild();
}

void InvalidateCmcCache()
{
    for (int i = 0; i < 4; ++i) g_slot[i] = i;
    for (int& v : g_offset) v = 0;
    g_dirty = true;
}

const char* ColorModelName(cme::ColorModel m)
{
    static const char* names[cme::COLOR_MODEL_COUNT] = {"RGB", "YUV", "HSV", "OKLCH", "LAB"};
    return (m >= 0 && m < cme::COLOR_MODEL_COUNT) ? names[m] : "?";
}
