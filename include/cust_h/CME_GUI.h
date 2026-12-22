// CME_GUI.h
#pragma once
#include "imgui.h"
#include "cmodel_editor.h"

namespace cme {
// Values must match the enum in cmodel_changer.h (checked in ui.cpp).
enum ColorModel { RGB = 0, YUV, HSV, OKLCH, LAB, COLOR_MODEL_COUNT };
}

// Draws the preview of the editor image; the sliders call editor.edit_ch0/1/2.
void DrawCmcPreview(cmodel_editor& editor, cme::ColorModel m, ImVec2 area);

// Call when a new editor is created: resets the layout and reloads the texture.
void InvalidateCmcCache();

const char* ColorModelName(cme::ColorModel m);
