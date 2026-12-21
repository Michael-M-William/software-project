// CME_GUI.h
#pragma once
#include <vector>
#include "imgui.h"

namespace cme {
enum ColorModel { RGB = 0, YUV, HSV, CMYK, OKLCH, LAB, COLOR_MODEL_COUNT };
}

struct RawImageInput {
    unsigned char* pixels = nullptr;
    int width = 0;
    int height = 0;
    int channels = 4;
    const char* label = nullptr;
};

void DrawCmcPreview(const RawImageInput& src, cme::ColorModel m, ImVec2 area);
void InvalidateCmcCache();
const char* ColorModelName(cme::ColorModel m);

// قيمة الـ slider لكل channel (إزاحة -255..255، الافتراضي 0)
extern int g_cmcOffset[3];

// بتطبق الإزاحات على buffer بصيغة RGBA (بتستخدم وقت Save)
void ApplyCmcOffsets(unsigned char* rgba, int pixelCount);
bool CmcHasOffsets();