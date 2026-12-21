// =====================================================================
//  toolbar_icons.h : أيقونات شريط الأدوات مرسومة بالكود + ألوان الأزرار
//  حطه في include/cust_h/ وبعدين  #include "toolbar_icons.h"  في ui.cpp
// =====================================================================
#pragma once
#include "imgui.h"
#include <cmath>

// أسماء الأيقونات
enum ToolIcon {
    TI_UNDO, TI_REDO, TI_RESET,
    TI_SELECT, TI_HAND, TI_SELECT_RECT,
    TI_PENCIL, TI_ARROW, TI_TEXT, TI_ERASER,
    TI_DROP, TI_IMAGE_ADD, TI_FILTERS, TI_WAND, TI_CROP,
    TI_BRUSH,      // فرشة رسم
    TI_RESIZE,     // تغيير الحجم
    TI_SLIDERS ,   // ضبط الصورة (Sliders)
    TI_COLOR_MODEL,    // دوائر RGB متداخلة
    TI_SAVE,            // حفظ الصورة (Floppy Disk)
    TI_SAVE_AS,
    // Rotation and flipping
    // Push sabour
    TI_ROTATE_CW,
    TI_ROTATE_CCW,
    TI_FLIP_H,
    TI_FLIP_V,
    TI_RESET_ZOOM,

    // Painting tools
    TI_PAINT_BUCKET,
    TI_SPRAY,
    TI_COLOR_PICKER,

    // Selection tools
    TI_SELECT_ELLIPSE,
    TI_SELECT_POLYGON,
    TI_LASSO,

    // Filters
    TI_GRAYSCALE,
    TI_SEPIA,
    TI_INVERT,
    TI_THRESHOLD,
    TI_BLUR,
    TI_SHARPEN,
    TI_BRIGHTNESS,
    TI_SATURATION,
    TI_EDGE,
    TI_PIXELATE,
    // shapes
    TI_CIRCLE,
    TI_RING,
    TI_RECTACLE,
    TI_FRAME,
    TI_LINE,
    TI_SELECT_COLOR,
    TI_MASK_ON,
    TI_MASK_OUT,
    TI_LIGHT_MODE,
    TI_DARK_MODE,
    TI_REVERSE,
    TI_CANCEL,
    TI_REMOVE_SELECTION
    // Pop Sabour
};

enum {NORMAL=0,RED,GREEN,BLUE};
// =====================================================================
//  الألوان: كل ألوان الأزرار في مكان واحد. عدّل الأرقام هنا وهتتطبق على كل الأزرار.
// =====================================================================
struct ButtonPalette {
    ImVec4 normal;        // لون الزرار العادي
    ImVec4 hovered;       // لون الزرار لما الماوس عليه
    ImVec4 active;        // لون الزرار وقت الضغط
    ImVec4 text;          // لون الكتابة جوه الزرار
    ImU32  icon;          // لون الأيقونة
    ImU32  icon_hover;    // لون الأيقونة لما الماوس عليها
    ImU32  underline;     // لون الخط اللي تحت الزرار (للأداة المختارة)
};
struct SliderPalette
{
    ImVec4 frame;
    ImVec4 grab;
    ImVec4 grab_active;
    ImVec4 text;
};


namespace ui_colors {

// الزرار العادي (الأدوات اللي مش مختارة)

// push sabour

        // Applies a palette to every ImGui::Button / ArrowButton until PopButtonPalette().
    inline void PushButtonPalette(const ButtonPalette& p)
    {
        ImGui::PushStyleColor(ImGuiCol_Button,        p.normal);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, p.hovered);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  p.active);
        ImGui::PushStyleColor(ImGuiCol_Text,          p.text);
    }

    inline void PopButtonPalette()
    {
        ImGui::PopStyleColor(4);   // must match the 4 pushes above
    }

    inline ButtonPalette TransformPalette()     // used for resizing icons
    {
        return {
            ImVec4(0.25f, 0.25f, 0.25f, 1.0f), // Normal: slightly lighter
            ImVec4(0.32f, 0.32f, 0.32f, 1.0f), // Hovered
            ImVec4(0.25f, 0.40f, 0.16f, 1.0f), // Active
            ImVec4(0.75f, 0.75f, 0.75f, 1.0f), // Text
            IM_COL32(200, 200, 200, 255),
            IM_COL32(255, 255, 255, 255),
            IM_COL32(110, 210, 35, 255)
        };
    }

    inline ButtonPalette RedPallete()     // used for resizing icons
    {
        return {
            ImVec4(0.45f, 0.12f, 0.12f, 1.0f), // Normal: dark red
            ImVec4(0.65f, 0.18f, 0.18f, 1.0f), // Hovered: brighter red
            ImVec4(0.35f, 0.08f, 0.08f, 1.0f), // Active: deep red
            ImVec4(1.0f, 0.85f, 0.85f, 1.0f),  // Text: light red/white

            IM_COL32(220, 100, 100, 255), // Icon normal
            IM_COL32(255, 150, 150, 255), // Icon hovered
            IM_COL32(255,  65,  65, 255)  // Icon active
        };
    }

    inline ButtonPalette GreenPallete()     // used for resizing icons
    {
        return {
            ImVec4(0.12f, 0.38f, 0.20f, 1.0f), // Normal: dark green
            ImVec4(0.18f, 0.55f, 0.28f, 1.0f), // Hovered: brighter green
            ImVec4(0.08f, 0.28f, 0.13f, 1.0f), // Active: deep green
            ImVec4(0.85f, 1.0f, 0.88f, 1.0f),  // Text: light green/white

            IM_COL32(100, 210, 130, 255), // Icon normal
            IM_COL32(150, 255, 175, 255), // Icon hovered
            IM_COL32( 65, 220,  95, 255)  // Icon active
        };
    }

//pop sabour
inline ButtonPalette Normal()
{
    return { ImVec4(0.11f, 0.11f, 0.11f, 1.0f), ImVec4(0.22f, 0.22f, 0.22f, 1.0f),
             ImVec4(0.25f, 0.40f, 0.16f, 1.0f), ImVec4(0.75f, 0.75f, 0.75f, 1.0f),
             IM_COL32(200, 200, 200, 255), IM_COL32(255, 255, 255, 255), IM_COL32(110, 210, 35, 255) };
}

// الأداة المختارة (أخضر)
inline ButtonPalette Selected()
{
    return { ImVec4(0.20f, 0.32f, 0.13f, 1.0f), ImVec4(0.25f, 0.40f, 0.16f, 1.0f),
             ImVec4(0.25f, 0.40f, 0.16f, 1.0f), ImVec4(1.0f, 1.0f, 1.0f, 1.0f),
             IM_COL32(110, 210, 35, 255), IM_COL32(110, 210, 35, 255), IM_COL32(110, 210, 35, 255) };
}

// زراير الأكشن الخطر (زي Reset)
inline ButtonPalette Danger()
{
    return { ImVec4(0.32f, 0.11f, 0.11f, 1.0f), ImVec4(0.45f, 0.16f, 0.16f, 1.0f),
             ImVec4(0.55f, 0.20f, 0.20f, 1.0f), ImVec4(1.0f, 0.85f, 0.85f, 1.0f),
             IM_COL32(230, 120, 120, 255), IM_COL32(255, 160, 160, 255), IM_COL32(230, 90, 90, 255) };
}

inline ButtonPalette Blue()
{
    return { ImVec4(0.12f, 0.20f, 0.35f, 1.0f),   // normal
             ImVec4(0.18f, 0.28f, 0.45f, 1.0f),   // hovered
             ImVec4(0.22f, 0.34f, 0.52f, 1.0f),   // active
             ImVec4(1.0f, 1.0f, 1.0f, 1.0f),      // text
             IM_COL32(150, 190, 255, 255),        // icon
             IM_COL32(200, 220, 255, 255),        // icon hover
             IM_COL32(90, 150, 255, 255) };       // underline
}

} // namespace ui_colors


// ---------------------------------------------------------------------
//  Helpers للألوان والتوسيط
// ---------------------------------------------------------------------

// بيطبق الألوان على الزراير اللي بعده لحد ما تنادي pop_palette
inline void push_palette(const ButtonPalette& p)
{
    ImGui::PushStyleColor(ImGuiCol_Button,        p.normal);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, p.hovered);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  p.active);
    ImGui::PushStyleColor(ImGuiCol_Text,          p.text);
}

inline void pop_palette()
{
    ImGui::PopStyleColor(4);
}

// زرار عادي بألوان من الـ palette
inline bool palette_button(const char* label, ImVec2 size, const ButtonPalette& p)
{
    push_palette(p);
    bool clicked = ImGui::Button(label, size);
    pop_palette();
    return clicked;
}

// يحرّك المؤشر عشان العنصر يبقى في نص المساحة المتاحة
inline void center_cursor_x(float item_w)
{
    float avail = ImGui::GetContentRegionAvail().x;
    if (avail > item_w)
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (avail - item_w) * 0.5f);
}

// زرار في نص السطر
inline bool centered_button(const char* label, ImVec2 size, const ButtonPalette& p)
{
    center_cursor_x(size.x);
    return palette_button(label, size, p);
}

// كتابة في نص السطر
inline void centered_text(const char* text)
{
    center_cursor_x(ImGui::CalcTextSize(text).x);
    ImGui::TextUnformatted(text);
}

namespace tbicons {

// الأدوات المساعدة: بتحوّل نقطة من مربع (0..1) لمكانها الحقيقي على الشاشة
struct Ctx {
    ImDrawList* dl;
    ImVec2 c;        // مركز الأيقونة
    float  s;        // حجمها بالبكسل
    ImU32  col;      // لونها
    float  th;       // سمك الخط

    ImVec2 P(float x, float y) const { return ImVec2(c.x + (x - 0.5f) * s, c.y + (y - 0.5f) * s); }
    float  R(float r) const { return r * s; }                       // نصف قطر من نسبة لبكسل
    void   Line(float x1, float y1, float x2, float y2) const { dl->AddLine(P(x1, y1), P(x2, y2), col, th); }
};

// خط متقطع بين نقطتين
inline void DashedLine(const Ctx& k, ImVec2 a, ImVec2 b, float dash, float gap)
{
    float dx = b.x - a.x, dy = b.y - a.y;
    float len = std::sqrt(dx * dx + dy * dy);
    if (len < 0.001f) return;
    dx /= len; dy /= len;
    for (float t = 0.0f; t < len; t += dash + gap) {
        float e = (t + dash < len) ? t + dash : len;
        k.dl->AddLine(ImVec2(a.x + dx * t, a.y + dy * t), ImVec2(a.x + dx * e, a.y + dy * e), k.col, k.th);
    }
}

// رأس سهم عند النقطة tip، واتجاهه dir (متجه طوله 1)
inline void ArrowHead(const Ctx& k, ImVec2 tip, ImVec2 dir, float size)
{
    ImVec2 n(-dir.y, dir.x);
    ImVec2 a(tip.x - dir.x * size + n.x * size * 0.75f, tip.y - dir.y * size + n.y * size * 0.75f);
    ImVec2 b(tip.x - dir.x * size - n.x * size * 0.75f, tip.y - dir.y * size - n.y * size * 0.75f);
    k.dl->AddLine(tip, a, k.col, k.th);
    k.dl->AddLine(tip, b, k.col, k.th);
}

inline void Plus(const Ctx& k, float x, float y, float r)
{
    k.Line(x - r, y, x + r, y);
    k.Line(x, y - r, x, y + r);
}

// ---------------------------------------------------------------- الأيقونات
inline void Undo(const Ctx& k)
{
    const float PI = 3.14159265f;
    ImVec2 p[3] = { k.P(0.33f, 0.22f), k.P(0.16f, 0.40f), k.P(0.33f, 0.58f) };
    k.dl->AddPolyline(p, 3, k.col, 0, k.th);
    k.dl->PathLineTo(k.P(0.16f, 0.40f));
    k.dl->PathLineTo(k.P(0.52f, 0.40f));
    k.dl->PathArcTo(k.P(0.52f, 0.60f), k.R(0.20f), -PI * 0.5f, PI * 0.5f);
    k.dl->PathLineTo(k.P(0.30f, 0.80f));
    k.dl->PathStroke(k.col, 0, k.th);
}

inline void Redo(const Ctx& k)
{
    const float PI = 3.14159265f;
    ImVec2 p[3] = { k.P(0.67f, 0.22f), k.P(0.84f, 0.40f), k.P(0.67f, 0.58f) };
    k.dl->AddPolyline(p, 3, k.col, 0, k.th);
    k.dl->PathLineTo(k.P(0.70f, 0.80f));
    k.dl->PathArcTo(k.P(0.48f, 0.60f), k.R(0.20f), PI * 0.5f, PI * 1.5f);
    k.dl->PathLineTo(k.P(0.84f, 0.40f));
    k.dl->PathStroke(k.col, 0, k.th);
}

inline void Reset(const Ctx& k)
{
    const float PI = 3.14159265f;
    ImVec2 c = k.P(0.5f, 0.5f);
    float  r = k.R(0.30f);
    for (int i = 0; i < 2; i++) {
        float a0 = PI * (i == 0 ? -0.80f : 0.20f);
        float a1 = PI * (i == 0 ?  0.00f : 1.00f);
        k.dl->PathArcTo(c, r, a0, a1);
        k.dl->PathStroke(k.col, 0, k.th);
        ImVec2 e(c.x + r * std::cos(a1), c.y + r * std::sin(a1));
        ImVec2 dir(-std::sin(a1), std::cos(a1));
        ArrowHead(k, e, dir, k.R(0.15f));
    }
}

inline void Select(const Ctx& k)
{
    ImVec2 p[7] = { k.P(0.30f, 0.10f), k.P(0.30f, 0.82f), k.P(0.46f, 0.66f), k.P(0.58f, 0.92f),
                    k.P(0.68f, 0.87f), k.P(0.56f, 0.62f), k.P(0.78f, 0.62f) };
    k.dl->AddPolyline(p, 7, k.col, ImDrawFlags_Closed, k.th);
}

inline void Hand(const Ctx& k)
{
    const float PI = 3.14159265f;
    const float tops[4] = { 0.30f, 0.16f, 0.14f, 0.24f };
    for (int i = 0; i < 4; i++) {
        float x0 = 0.28f + 0.11f * i, x1 = x0 + 0.11f, y = tops[i], r = 0.055f;
        k.Line(x0, y + r, x0, 0.58f);
        k.Line(x1, y + r, x1, 0.58f);
        k.dl->PathArcTo(k.P((x0 + x1) * 0.5f, y + r), k.R(r), PI, PI * 2.0f);
        k.dl->PathStroke(k.col, 0, k.th);
    }
    k.Line(0.28f, 0.58f, 0.28f, 0.72f);
    k.Line(0.28f, 0.72f, 0.40f, 0.88f);
    k.Line(0.40f, 0.88f, 0.62f, 0.88f);
    k.Line(0.62f, 0.88f, 0.72f, 0.72f);
    k.Line(0.72f, 0.72f, 0.72f, 0.58f);
    k.Line(0.28f, 0.66f, 0.14f, 0.52f);
    k.Line(0.14f, 0.52f, 0.18f, 0.46f);
    k.Line(0.18f, 0.46f, 0.28f, 0.54f);
}

inline void SelectRect(const Ctx& k)
{
    ImVec2 a = k.P(0.14f, 0.22f), b = k.P(0.86f, 0.78f);
    float d = k.R(0.10f), g = k.R(0.07f);
    DashedLine(k, ImVec2(a.x, a.y), ImVec2(b.x, a.y), d, g);
    DashedLine(k, ImVec2(b.x, a.y), ImVec2(b.x, b.y), d, g);
    DashedLine(k, ImVec2(b.x, b.y), ImVec2(a.x, b.y), d, g);
    DashedLine(k, ImVec2(a.x, b.y), ImVec2(a.x, a.y), d, g);
}

inline void Pencil(const Ctx& k)
{
    ImVec2 T(0.16f, 0.84f), E(0.78f, 0.22f);
    float  dx = E.x - T.x, dy = E.y - T.y, len = std::sqrt(dx * dx + dy * dy);
    dx /= len; dy /= len;
    float nx = -dy * 0.075f, ny = dx * 0.075f;
    ImVec2 N(T.x + dx * 0.17f, T.y + dy * 0.17f);
    ImVec2 p[6] = { k.P(T.x, T.y), k.P(N.x + nx, N.y + ny), k.P(E.x + nx, E.y + ny),
                    k.P(E.x - nx, E.y - ny), k.P(N.x - nx, N.y - ny), k.P(T.x, T.y) };
    k.dl->AddPolyline(p, 5, k.col, ImDrawFlags_Closed, k.th);
    k.dl->AddLine(k.P(N.x + nx, N.y + ny), k.P(N.x - nx, N.y - ny), k.col, k.th);
}

// فرشة رسم: مقبض + جلبة + شعر بيخلص في طرف مدبب
inline void Brush(const Ctx& k)
{
    const float dx = -0.7071f, dy = 0.7071f;     // محور الفرشة (من المقبض ناحية الشعر)
    const float nx =  0.7071f, ny = 0.7071f;     // العمودي على المحور
    const float fx = 0.52f,    fy = 0.44f;       // مركز الجلبة
    auto pt = [&](float a, float b) { return k.P(fx + a * dx + b * nx, fy + a * dy + b * ny); };

    k.Line(0.80f, 0.16f, fx - 0.07f * dx, fy - 0.07f * dy);                       // المقبض
    ImVec2 ferrule[4] = { pt(-0.07f, -0.06f), pt(0.07f, -0.06f), pt(0.07f, 0.06f), pt(-0.07f, 0.06f) };
    k.dl->AddPolyline(ferrule, 4, k.col, ImDrawFlags_Closed, k.th);               // الجلبة
    ImVec2 head[5] = { pt(0.07f, -0.06f), pt(0.20f, -0.10f), pt(0.36f, 0.00f),
                       pt(0.20f, 0.10f), pt(0.07f, 0.06f) };
    k.dl->AddPolyline(head, 5, k.col, 0, k.th);                                   // الشعر
}

// تغيير الحجم: سهم قطري في الاتجاهين + زوايا
inline void Resize(const Ctx& k)
{
    ImVec2 d(0.7071f, 0.7071f);
    k.Line(0.22f, 0.22f, 0.78f, 0.78f);
    ArrowHead(k, k.P(0.80f, 0.80f), d, k.R(0.16f));
    ArrowHead(k, k.P(0.20f, 0.20f), ImVec2(-d.x, -d.y), k.R(0.16f));
    k.Line(0.56f, 0.10f, 0.90f, 0.10f);                                            // زوايا الإطار
    k.Line(0.90f, 0.10f, 0.90f, 0.44f);
    k.Line(0.10f, 0.56f, 0.10f, 0.90f);
    k.Line(0.10f, 0.90f, 0.44f, 0.90f);
}

inline void Arrow(const Ctx& k)
{
    k.Line(0.20f, 0.80f, 0.80f, 0.20f);
    k.Line(0.80f, 0.20f, 0.52f, 0.20f);
    k.Line(0.80f, 0.20f, 0.80f, 0.48f);
}

inline void Text(const Ctx& k)
{
    k.Line(0.22f, 0.22f, 0.78f, 0.22f);
    k.Line(0.50f, 0.22f, 0.50f, 0.80f);
    k.Line(0.40f, 0.80f, 0.60f, 0.80f);
    k.Line(0.22f, 0.22f, 0.22f, 0.30f);
    k.Line(0.78f, 0.22f, 0.78f, 0.30f);
}

inline void Eraser(const Ctx& k)
{
    float dx = 0.7071f, dy = -0.7071f;
    float nx = 0.7071f * 0.13f, ny = 0.7071f * 0.13f;
    float cx = 0.50f, cy = 0.46f, h = 0.27f;
    ImVec2 p[4] = { k.P(cx - dx * h + nx, cy - dy * h + ny), k.P(cx + dx * h + nx, cy + dy * h + ny),
                    k.P(cx + dx * h - nx, cy + dy * h - ny), k.P(cx - dx * h - nx, cy - dy * h - ny) };
    k.dl->AddPolyline(p, 4, k.col, ImDrawFlags_Closed, k.th);
    k.dl->AddLine(k.P(cx - dx * 0.02f + nx, cy - dy * 0.02f + ny),
                  k.P(cx - dx * 0.02f - nx, cy - dy * 0.02f - ny), k.col, k.th);
    k.Line(0.22f, 0.86f, 0.80f, 0.86f);
}

inline void Drop(const Ctx& k)
{
    const float a = 0.5028f;
    ImVec2 c = k.P(0.5f, 0.62f);
    float  r = k.R(0.26f);
    k.dl->PathLineTo(k.P(0.5f, 0.08f));
    k.dl->PathLineTo(ImVec2(c.x + r * std::cos(-a), c.y + r * std::sin(-a)));
    k.dl->PathArcTo(c, r, -a, 3.14159265f + a);
    k.dl->PathStroke(k.col, ImDrawFlags_Closed, k.th);
}

inline void ImageAdd(const Ctx& k)
{
    k.dl->AddRect(k.P(0.12f, 0.18f), k.P(0.76f, 0.70f), k.col, k.R(0.05f), 0, k.th);
    ImVec2 m[5] = { k.P(0.15f, 0.64f), k.P(0.35f, 0.44f), k.P(0.48f, 0.57f), k.P(0.58f, 0.49f), k.P(0.73f, 0.64f) };
    k.dl->AddPolyline(m, 5, k.col, 0, k.th);
    k.dl->AddCircle(k.P(0.32f, 0.33f), k.R(0.055f), k.col, 0, k.th);
    Plus(k, 0.82f, 0.78f, 0.13f);
}

inline void Filters(const Ctx& k)
{
    float r = k.R(0.21f);
    k.dl->AddCircle(k.P(0.38f, 0.40f), r, k.col, 0, k.th);
    k.dl->AddCircle(k.P(0.62f, 0.40f), r, k.col, 0, k.th);
    k.dl->AddCircle(k.P(0.50f, 0.62f), r, k.col, 0, k.th);
}

inline void Wand(const Ctx& k)
{
    k.Line(0.16f, 0.84f, 0.58f, 0.42f);
    k.Line(0.22f, 0.90f, 0.64f, 0.48f);
    k.Line(0.16f, 0.84f, 0.22f, 0.90f);
    k.Line(0.58f, 0.42f, 0.64f, 0.48f);
    Plus(k, 0.74f, 0.26f, 0.12f);
    Plus(k, 0.50f, 0.16f, 0.07f);
    Plus(k, 0.86f, 0.52f, 0.07f);
}

inline void Crop(const Ctx& k)
{
    ImVec2 a[3] = { k.P(0.28f, 0.10f), k.P(0.28f, 0.72f), k.P(0.90f, 0.72f) };
    ImVec2 b[3] = { k.P(0.10f, 0.28f), k.P(0.72f, 0.28f), k.P(0.72f, 0.90f) };
    k.dl->AddPolyline(a, 3, k.col, 0, k.th);
    k.dl->AddPolyline(b, 3, k.col, 0, k.th);
}

inline void Sliders(const Ctx& k)        // 3 خطوط أفقية كل واحد فيه مقبض
{
    const float ys[3] = { 0.25f, 0.50f, 0.75f };   // ارتفاع كل خط
    const float kx[3] = { 0.30f, 0.68f, 0.44f };   // مكان المقبض على كل خط
    for (int i = 0; i < 3; i++) {
        k.Line(0.12f, ys[i], 0.88f, ys[i]);
        k.dl->AddCircleFilled(k.P(kx[i], ys[i]), k.R(0.085f), k.col, 12);
    }
}

// 3 دوائر متداخلة زي قنوات RGB
// في namespace tbicons، بدل الدالة القديمة ColorModel
inline void ColorModelIcon(const Ctx& k)
{
    const float r = k.R(0.22f);
    k.dl->AddCircleFilled(k.P(0.38f, 0.40f), r, IM_COL32(235,  70,  70, 190), 24); // R
    k.dl->AddCircleFilled(k.P(0.62f, 0.40f), r, IM_COL32( 70, 210,  90, 190), 24); // G
    k.dl->AddCircleFilled(k.P(0.50f, 0.62f), r, IM_COL32( 70, 130, 240, 190), 24); // B
}

// أيقونة الحفظ: فلوبي ديسك بنفس أسلوب الخطوط النظيف
inline void Save(const Ctx& k)
{
    // الجسم الخارجي مع الزاوية المشطوفة فوق يمين
    ImVec2 body[5] = {
        k.P(0.14f, 0.14f),
        k.P(0.68f, 0.14f),
        k.P(0.86f, 0.32f),
        k.P(0.86f, 0.86f),
        k.P(0.14f, 0.86f)
    };
    k.dl->AddPolyline(body, 5, k.col, ImDrawFlags_Closed, k.th);

    // الجزء العلوي (الـ shutter)
    ImVec2 shutter[4] = {
        k.P(0.28f, 0.14f),
        k.P(0.28f, 0.38f),
        k.P(0.60f, 0.38f),
        k.P(0.60f, 0.14f)
    };
    k.dl->AddPolyline(shutter, 4, k.col, 0, k.th);

    // مساحة الليبل السفلية + خط داخلي بسيط
    ImVec2 label[4] = {
        k.P(0.26f, 0.86f),
        k.P(0.26f, 0.54f),
        k.P(0.74f, 0.54f),
        k.P(0.74f, 0.86f)
    };
    k.dl->AddPolyline(label, 4, k.col, 0, k.th);
    k.Line(0.36f, 0.70f, 0.64f, 0.70f);
}

// push sabour

inline void RotateCCW(const Ctx& k)
{
    const float PI = 3.14159265f;
    ImVec2 c = k.P(0.5f, 0.5f);
    float r = k.R(0.30f);

    k.dl->PathArcTo(c, r, -PI * 0.75f, PI * 0.85f);
    k.dl->PathStroke(k.col, 0, k.th);

    ImVec2 tip = k.P(0.77f, 0.22f);
    ArrowHead(k, tip, ImVec2(0.8f, -0.6f), k.R(0.17f));
}

inline void RotateCW(const Ctx& k)
{
    const float PI = 3.14159265f;
    ImVec2 c = k.P(0.5f, 0.5f);
    float r = k.R(0.30f);

    k.dl->PathArcTo(c, r, PI * 0.15f, PI * 1.75f);
    k.dl->PathStroke(k.col, 0, k.th);

    ImVec2 tip = k.P(0.23f, 0.22f);
    ArrowHead(k, tip, ImVec2(-0.8f, -0.6f), k.R(0.17f));
}

inline void FlipV(const Ctx& k)
{
    k.Line(0.5f, 0.12f, 0.5f, 0.88f);

    k.Line(0.12f, 0.25f, 0.40f, 0.25f);
    k.Line(0.12f, 0.25f, 0.12f, 0.75f);
    k.Line(0.12f, 0.75f, 0.40f, 0.75f);

    k.Line(0.88f, 0.25f, 0.60f, 0.25f);
    k.Line(0.88f, 0.25f, 0.88f, 0.75f);
    k.Line(0.88f, 0.75f, 0.60f, 0.75f);
}

inline void FlipH(const Ctx& k)
{
    k.Line(0.12f, 0.5f, 0.88f, 0.5f);

    k.Line(0.25f, 0.12f, 0.25f, 0.40f);
    k.Line(0.25f, 0.12f, 0.75f, 0.12f);
    k.Line(0.75f, 0.12f, 0.75f, 0.40f);

    k.Line(0.25f, 0.88f, 0.25f, 0.60f);
    k.Line(0.25f, 0.88f, 0.75f, 0.88f);
    k.Line(0.75f, 0.88f, 0.75f, 0.60f);
}

    // selection icons

    inline void SelectEllipse(const Ctx& k)
{
    ImVec2 p[32];

    const float PI = 3.14159265f;

    for (int i = 0; i < 32; i++)
    {
        float a = 2.0f * PI * i / 32.0f;

        p[i] = k.P(
            0.5f + 0.36f * std::cos(a),
            0.5f + 0.28f * std::sin(a)
        );
    }

    k.dl->AddPolyline(p, 32, k.col, ImDrawFlags_Closed, k.th);
}

inline void SelectPolygon(const Ctx& k)
{
    ImVec2 p[6] = {
        k.P(0.20f, 0.30f),
        k.P(0.55f, 0.12f),
        k.P(0.85f, 0.38f),
        k.P(0.75f, 0.80f),
        k.P(0.35f, 0.88f),
        k.P(0.12f, 0.55f)
    };

    k.dl->AddPolyline(p, 6, k.col, ImDrawFlags_Closed, k.th);

    for (int i = 0; i < 6; i++)
        k.dl->AddCircleFilled(p[i], k.R(0.035f), k.col);
}

inline void Lasso(const Ctx& k)
{
    const float PI = 3.14159265f;

    ImVec2 c = k.P(0.48f, 0.42f);

    k.dl->PathArcTo(c, k.R(0.32f), 0.0f, 2.0f * PI);
    k.dl->PathStroke(k.col, 0, k.th);

    k.Line(0.68f, 0.65f, 0.85f, 0.85f);

    k.dl->AddCircleFilled(
        k.P(0.85f, 0.85f), k.R(0.04f), k.col
    );
}

inline void ResetZoom(Ctx& x)
{
    constexpr float kD       = 0.70710678f; // cos(45°)
    constexpr float kRadius  = 0.27f;       // lens radius
    constexpr float kHandle  = 0.20f;       // handle length beyond the lens edge

    // Icon extents along each axis, relative to the lens centre:
    // from -kRadius (lens left/top) to kD*(kRadius + kHandle) (handle tip).
    constexpr float kMin = -kRadius;
    constexpr float kMax =  kD * (kRadius + kHandle);

    // Place the lens centre so the icon's bounding box is centred
    // on the button centre (0.5, 0.5) in top-left-origin coordinates.
    constexpr float kCentre = 0.5f;
    constexpr float kOffset = kCentre - (kMin + kMax) * 0.5f;

    const float cx = kOffset;
    const float cy = kOffset;

    const ImVec2 lensC = x.P(cx, cy);
    const float  lensR = x.s * kRadius;

    // 1. Lens
    x.dl->AddCircle(lensC, lensR, x.col, 32, x.th);

    // 2. Handle: starts on the lens edge, runs along the 45° diagonal
    x.dl->AddLine(
        x.P(cx + kD * kRadius,             cy + kD * kRadius),
        x.P(cx + kD * (kRadius + kHandle), cy + kD * (kRadius + kHandle)),
        x.col, x.th);

    // 3. Reset arrow: an arc concentric with the lens
    const float arcR = x.s * 0.14f;
    const float a0   = -1.5707963f + 0.55f;      // start near the top
    const float a1   = a0 + 1.5f * 3.1415926f;   // ~270° sweep

    x.dl->PathArcTo(lensC, arcR, a0, a1, 24);
    x.dl->PathStroke(x.col, ImDrawFlags_None, x.th);

    // 4. Arrow head at the end of the arc, aligned to the tangent
    const ImVec2 radial  (cosf(a1), sinf(a1));
    const ImVec2 tangent (-sinf(a1), cosf(a1));
    const ImVec2 endPt   (lensC.x + radial.x * arcR, lensC.y + radial.y * arcR);

    const float headLen = x.s * 0.09f;
    const float headW   = x.s * 0.065f;

    const ImVec2 tip  (endPt.x + tangent.x * headLen * 0.6f,
                       endPt.y + tangent.y * headLen * 0.6f);
    const ImVec2 baseC(endPt.x - tangent.x * headLen * 0.4f,
                       endPt.y - tangent.y * headLen * 0.4f);
    const ImVec2 b1(baseC.x + radial.x * headW, baseC.y + radial.y * headW);
    const ImVec2 b2(baseC.x - radial.x * headW, baseC.y - radial.y * headW);

    x.dl->AddTriangleFilled(tip, b1, b2, x.col);
}

inline void PaintBucket(const Ctx& k)
{
    ImVec2 p[5] = {
        k.P(0.20f, 0.30f),
        k.P(0.65f, 0.30f),
        k.P(0.80f, 0.65f),
        k.P(0.35f, 0.85f),
        k.P(0.20f, 0.65f)
    };

    k.dl->AddPolyline(p, 5, k.col, ImDrawFlags_Closed, k.th);

    k.Line(0.25f, 0.25f, 0.70f, 0.25f);
    k.Line(0.35f, 0.30f, 0.50f, 0.12f);

    k.dl->AddCircleFilled(
        k.P(0.83f, 0.82f), k.R(0.06f), k.col
    );
}

inline void Spray(const Ctx& k)
{
    k.dl->AddRect(
        k.P(0.18f, 0.35f),
        k.P(0.65f, 0.80f),
        k.col, k.R(0.04f), 0, k.th
    );

    k.Line(0.30f, 0.35f, 0.30f, 0.20f);
    k.Line(0.30f, 0.20f, 0.75f, 0.20f);
    k.Line(0.75f, 0.20f, 0.85f, 0.28f);

    k.dl->AddCircleFilled(k.P(0.78f, 0.40f), k.R(0.025f), k.col);
    k.dl->AddCircleFilled(k.P(0.92f, 0.52f), k.R(0.025f), k.col);
    k.dl->AddCircleFilled(k.P(0.72f, 0.58f), k.R(0.025f), k.col);
}

inline void ColorPicker(const Ctx& k)
{
    const ImU32 red = IM_COL32(210, 54, 51, 255);

    k.dl->AddLine(
        k.P(0.20f, 0.80f),
        k.P(0.72f, 0.28f),
        red, k.th
    );

    ImVec2 p[4] = {
        k.P(0.65f, 0.22f),
        k.P(0.82f, 0.39f),
        k.P(0.72f, 0.49f),
        k.P(0.55f, 0.32f)
    };

    k.dl->AddPolyline(
        p, 4, red, ImDrawFlags_Closed, k.th
    );

    k.dl->AddCircle(
        k.P(0.18f, 0.82f),
        k.R(0.09f),
        red, 0, k.th
    );
}

inline void Circle(const Ctx& k)
{
    k.dl->AddCircle(
        k.P(0.5f, 0.5f),
        k.R(0.32f),
        k.col, 0, k.th
    );
}

inline void Ring(const Ctx& k)
{
    k.dl->AddCircle(
        k.P(0.5f, 0.5f),
        k.R(0.36f),
        k.col, 0, k.th
    );

    k.dl->AddCircle(
        k.P(0.5f, 0.5f),
        k.R(0.20f),
        k.col, 0, k.th
    );
    k.dl->AddCircle(
        k.P(0.5f, 0.5f),
        k.R(0.12f),
        k.col, 0, k.th
    );
    k.dl->AddCircle(
        k.P(0.5f, 0.5f),
        k.R(0.07f),
        k.col, 0, k.th
    );
    k.dl->AddCircle(
        k.P(0.5f, 0.5f),
        k.R(0.04f),
        k.col, 0, k.th
    );
}

inline void Line(const Ctx& k)
{
    k.Line(0.18f, 0.80f, 0.82f, 0.20f);

    // Starting point
    k.dl->AddCircleFilled(
        k.P(0.18f, 0.80f),
        k.R(0.055f),
        k.col
    );

    // Ending point
    k.dl->AddCircleFilled(
        k.P(0.82f, 0.20f),
        k.R(0.055f),
        k.col
    );
}

inline void Rectangle(const Ctx& k)
{
    k.dl->AddRect(
        k.P(0.16f, 0.22f),
        k.P(0.84f, 0.78f),
        k.col, 0.0f, 0, k.th
    );
}

inline void Frame(const Ctx& k)
{
    // Top-left
    k.Line(0.18f, 0.38f, 0.18f, 0.18f);
    k.Line(0.18f, 0.18f, 0.38f, 0.18f);

    // Top-right
    k.Line(0.62f, 0.18f, 0.82f, 0.18f);
    k.Line(0.82f, 0.18f, 0.82f, 0.38f);

    // Bottom-left
    k.Line(0.18f, 0.62f, 0.18f, 0.82f);
    k.Line(0.18f, 0.82f, 0.38f, 0.82f);

    // Bottom-right
    k.Line(0.62f, 0.82f, 0.82f, 0.82f);
    k.Line(0.82f, 0.82f, 0.82f, 0.62f);
}

inline void Cancel(const Ctx& k)
{
    const ImU32 red = IM_COL32(255, 55, 55, 255);

    k.dl->AddLine(k.P(0.25f, 0.25f), k.P(0.75f, 0.75f), red, k.th);
    k.dl->AddLine(k.P(0.75f, 0.25f), k.P(0.25f, 0.75f), red, k.th);
}

inline void MaskOn(const Ctx& k)
{
    // Eye outline
    k.dl->PathArcTo(
        k.P(0.5f, 0.5f),
        k.R(0.32f),
        0.25f,
        2.89f
    );

    k.dl->PathStroke(k.col, 0, k.th);

    k.dl->PathArcTo(
        k.P(0.5f, 0.5f),
        k.R(0.32f),
        3.39f,
        5.89f
    );

    k.dl->PathStroke(k.col, 0, k.th);

    // Pupil
    k.dl->AddCircleFilled(
        k.P(0.5f, 0.5f),
        k.R(0.12f),
        k.col
    );
}

inline void MaskOut(const Ctx& k)
{
    // Eye outline
    k.dl->PathArcTo(
        k.P(0.5f, 0.5f),
        k.R(0.32f),
        0.25f,
        2.89f
    );

    k.dl->PathStroke(k.col, 0, k.th);

    k.dl->PathArcTo(
        k.P(0.5f, 0.5f),
        k.R(0.32f),
        3.39f,
        5.89f
    );

    k.dl->PathStroke(k.col, 0, k.th);

    // Pupil
    k.dl->AddCircle(
        k.P(0.5f, 0.5f),
        k.R(0.12f),
        k.col, 0, k.th
    );

    // Cross
    k.Line(0.18f, 0.82f, 0.82f, 0.18f);
}

inline void Reverse(const Ctx& k)
{
    // Upper arrow: right to left
    k.Line(0.78f, 0.32f, 0.22f, 0.32f);
    k.Line(0.22f, 0.32f, 0.38f, 0.17f);
    k.Line(0.22f, 0.32f, 0.38f, 0.47f);

    // Lower arrow: left to right
    k.Line(0.22f, 0.68f, 0.78f, 0.68f);
    k.Line(0.78f, 0.68f, 0.62f, 0.53f);
    k.Line(0.78f, 0.68f, 0.62f, 0.83f);
}

inline void Sun(const Ctx& k)
{
    const float PI = 3.14159265f;
    ImVec2 c = k.P(0.5f, 0.5f);

    k.dl->AddCircle(c, k.R(0.17f), k.col, 0, k.th);

    for (int i = 0; i < 8; i++)
    {
        float a = i * PI / 4.0f;

        float x1 = 0.5f + 0.25f * cosf(a);
        float y1 = 0.5f + 0.25f * sinf(a);

        float x2 = 0.5f + 0.38f * cosf(a);
        float y2 = 0.5f + 0.38f * sinf(a);

        k.Line(x1, y1, x2, y2);
    }
}

inline void Moon(const Ctx& k)
{
    const float PI = 3.14159265f;

    k.dl->PathArcTo(
        k.P(0.5f, 0.5f),
        k.R(0.32f),
        -PI * 0.35f,
        PI * 1.35f
    );

    k.dl->PathStroke(k.col, 0, k.th);

    k.dl->PathLineTo(k.P(0.72f, 0.18f));

    k.dl->PathStroke(k.col, 0, k.th);
}

/*
inline void ColorSelection(const Ctx& k)
{
    const ImU32 red = IM_COL32(230, 55, 55, 255);

    // Palette outline
    k.dl->AddCircle(
        k.P(0.45f, 0.48f),
        k.R(0.34f),
        red, 0, k.th
    );

    // Red color spots
    k.dl->AddCircleFilled(k.P(0.34f, 0.32f), k.R(0.055f), red);
    k.dl->AddCircleFilled(k.P(0.58f, 0.30f), k.R(0.055f), red);
    k.dl->AddCircleFilled(k.P(0.67f, 0.52f), k.R(0.055f), red);
    k.dl->AddCircleFilled(k.P(0.36f, 0.63f), k.R(0.055f), red);

    // Handle
    k.dl->AddLine(
        k.P(0.68f, 0.72f),
        k.P(0.86f, 0.86f),
        red, k.th
    );
} */
inline void ColorSelection(const Ctx& k)
{
    const ImU32 red = IM_COL32(255, 0, 0, 255);

    k.dl->AddCircle(
        k.P(0.45f, 0.48f),
        k.R(0.34f),
        red, 0, 4.0f
    );

    k.dl->AddCircleFilled(
        k.P(0.45f, 0.48f),
        k.R(0.15f),
        red
    );
}
inline void RemoveSelection(const Ctx& k)
{
    // Selection rectangle
    k.dl->AddRect(
        k.P(0.18f, 0.22f),
        k.P(0.82f, 0.78f),
        k.col, 0.0f,
        ImDrawFlags_None, k.th
    );

    // Minus sign
    k.dl->AddLine(
        k.P(0.52f, 0.50f),
        k.P(0.78f, 0.50f),
        k.col, k.th * 1.5f
    );
}
//pop sabour

} // namespace tbicons

// ---------------------------------------------------------------------
//  ارسم أيقونة في أي مكان
// ---------------------------------------------------------------------
inline void draw_tool_icon(ImDrawList* dl, ToolIcon icon, ImVec2 center, float size, ImU32 col)
{
    tbicons::Ctx k{ dl, center, size, col, (size * 0.09f < 2.0f) ? 2.0f : size * 0.09f };
    switch (icon) {
        case TI_UNDO:        tbicons::Undo(k);       break;
        case TI_REDO:        tbicons::Redo(k);       break;
        case TI_RESET:       tbicons::Reset(k);      break;
        case TI_SELECT:      tbicons::Select(k);     break;
        case TI_HAND:        tbicons::Hand(k);       break;
        case TI_SELECT_RECT: tbicons::SelectRect(k); break;
        case TI_PENCIL:      tbicons::Pencil(k);     break;
        case TI_ARROW:       tbicons::Arrow(k);      break;
        case TI_TEXT:        tbicons::Text(k);       break;
        case TI_ERASER:      tbicons::Eraser(k);     break;
        case TI_DROP:        tbicons::Drop(k);       break;
        case TI_IMAGE_ADD:   tbicons::ImageAdd(k);   break;
        case TI_FILTERS:     tbicons::Filters(k);    break;
        case TI_WAND:        tbicons::Wand(k);       break;
        case TI_CROP:        tbicons::Crop(k);       break;
        case TI_BRUSH:       tbicons::Brush(k);      break;
        case TI_RESIZE:      tbicons::Resize(k);     break;
        case TI_SLIDERS:     tbicons::Sliders(k);    break;
        case TI_COLOR_MODEL: tbicons::ColorModelIcon(k); break;
        case TI_SAVE:        tbicons::Save(k);       break;
        //push sabour
        case TI_ROTATE_CW:  tbicons::RotateCW(k);  break;
        case TI_ROTATE_CCW: tbicons::RotateCCW(k); break;
        case TI_FLIP_H:     tbicons::FlipH(k);     break;
        case TI_FLIP_V:     tbicons::FlipV(k);     break;
        case ToolIcon::TI_RESET_ZOOM:tbicons::ResetZoom(k); break;
        // Selection
        case TI_SELECT_ELLIPSE: tbicons::SelectEllipse(k); break;
        case TI_SELECT_POLYGON: tbicons::SelectPolygon(k); break;
        case TI_LASSO:          tbicons::Lasso(k);         break;
        // Painting
        case TI_PAINT_BUCKET: tbicons::PaintBucket(k); break;
        case TI_SPRAY:        tbicons::Spray(k);       break;
        case TI_COLOR_PICKER: tbicons::ColorPicker(k); break;
        // SHAPES
        case TI_CIRCLE:      tbicons::Circle(k);         break;
        case TI_RING:        tbicons::Ring(k);           break;
        case TI_RECTACLE:    tbicons::Rectangle(k);      break;
        case TI_FRAME:       tbicons::Frame(k);          break;
        case TI_LINE:        tbicons::Line(k);           break;
        case TI_LIGHT_MODE:  tbicons::Sun(k);            break;
        case TI_DARK_MODE:   tbicons::Moon(k);           break;
        case TI_MASK_ON:     tbicons::MaskOn(k);         break;
        case TI_MASK_OUT:    tbicons::MaskOut(k);        break;
        case TI_CANCEL:      tbicons::Cancel(k);         break;
        case TI_SELECT_COLOR:tbicons::ColorSelection(k); break;
        case TI_REVERSE:     tbicons::Reverse(k);        break;
        case TI_REMOVE_SELECTION:     tbicons::RemoveSelection(k);        break;
        // pop sabour
    }
}

// ---------------------------------------------------------------------
//  زرار بأيقونة بألوان من ButtonPalette
//     underline : يرسم الخط الملون تحت الزرار (للأداة المختارة)
// ---------------------------------------------------------------------
inline bool icon_button_pal(const char* id, ToolIcon icon, const ButtonPalette& p, bool underline,
                            const char* tooltip, ImVec2 size, float icon_size)
{
    bool clicked = palette_button(id, size, p);      // الاسم اللي بيبدأ بـ ## مش بيظهر

    bool   hovered = ImGui::IsItemHovered();
    ImVec2 mn = ImGui::GetItemRectMin(), mx = ImGui::GetItemRectMax();
    ImVec2 center((mn.x + mx.x) * 0.5f, (mn.y + mx.y) * 0.5f);
    ImU32  col = hovered ? p.icon_hover : p.icon;

    draw_tool_icon(ImGui::GetWindowDrawList(), icon, center, icon_size, col);

    if (underline)
        ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(mn.x, mx.y - 3.0f), ImVec2(mx.x, mx.y), p.underline);
    if (tooltip) ImGui::SetItemTooltip("%s", tooltip);
    return clicked;
}

// نفس الدالة القديمة (selected = أخضر)، عشان الكود اللي في ui.cpp يفضل شغال
inline bool icon_button(const char* id, ToolIcon icon, bool selected, const char* tooltip,
                        ImVec2 size, float icon_size)
{
    return icon_button_pal(id, icon, selected ? ui_colors::Selected() : ui_colors::Normal(),
                           selected, tooltip, size, icon_size);
}


// push sabour

namespace ui_slider
{
        inline void ApplySliderPalette(const SliderPalette& p)
        {
            ImGui::PushStyleColor(ImGuiCol_FrameBg, p.frame);
            ImGui::PushStyleColor(ImGuiCol_SliderGrab, p.grab);
            ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, p.grab_active);
            ImGui::PushStyleColor(ImGuiCol_Text, p.text);
        }

        inline SliderPalette NormalSlider()
        {
            return {
                ImVec4(0.25f, 0.25f, 0.25f, 1.0f),     // normal
                ImVec4(0.5f, 0.5f, 0.5f, 1.0f),     // grab
                ImVec4(0.45f, 0.45f, 0.5f, 0.9f),     // grab active
                ImVec4(0.75f, 0.75f, 0.75f, 1.0f),     // text color
            };
        }
        inline SliderPalette RedSlider()
        {
            return {
                ImVec4(0.18f, 0.13f, 0.13f, 1.0f), // Frame
                ImVec4(0.85f, 0.29f, 0.29f, 1.0f), // Grab
                ImVec4(0.95f, 0.38f, 0.38f, 1.0f), // Active
                ImVec4(0.95f, 0.90f, 0.90f, 1.0f)  // Text
            };
        }

        inline SliderPalette GreenSlider()
        {
            return {
                ImVec4(0.13f, 0.17f, 0.14f, 1.0f),
                ImVec4(0.26f, 0.65f, 0.42f, 1.0f),
                ImVec4(0.35f, 0.76f, 0.51f, 1.0f),
                ImVec4(0.90f, 0.95f, 0.91f, 1.0f)
            };
        }

        inline SliderPalette BlueSlider()
        {
            return {
                ImVec4(0.13f, 0.15f, 0.19f, 1.0f),
                ImVec4(0.26f, 0.55f, 0.84f, 1.0f),
                ImVec4(0.36f, 0.66f, 0.95f, 1.0f),
                ImVec4(0.90f, 0.93f, 0.98f, 1.0f)
            };
        }

    inline bool Float_Slider(const char* label, float* value,float min_value, float max_value)
    {
        auto palette = ui_slider::NormalSlider();

        ui_slider::ApplySliderPalette(palette);

        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 15.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 20.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 15.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.02f, 0.02f));

        bool changed = ImGui::SliderFloat(label,value,min_value,max_value);

        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(4);

        return changed;
    }

    inline bool Int_Slider(const char* label, int* value,int min_value, int max_value,int type = 0)
    {
        auto palette = ui_slider::NormalSlider();
        if( type == RED ) { palette = ui_slider::RedSlider();}
        if( type == GREEN ) { palette = ui_slider::GreenSlider();}
        if( type == BLUE ) { palette = ui_slider::BlueSlider();}

        ui_slider::ApplySliderPalette(palette);

        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 15.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 20.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 15.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.02f, 0.02f));

        bool changed = ImGui::SliderInt(label,value,min_value,max_value);

        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(4);

        return changed;
    }
}

//pop sabour
//push sabour
namespace slider
{
    inline void ApplySliderPalette(const SliderPalette& p)
    {
        ImGui::PushStyleColor(ImGuiCol_FrameBg, p.frame);
        ImGui::PushStyleColor(ImGuiCol_SliderGrab, p.grab);
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, p.grab_active);
        ImGui::PushStyleColor(ImGuiCol_Text, p.text);
    }

    // Dark theme
    inline SliderPalette NormalSlider()
    {
        return {
            ImVec4(0.25f, 0.25f, 0.25f, 1.0f),  // Frame
            ImVec4(0.40f, 0.72f, 0.45f, 1.0f),  // Grab
            ImVec4(0.52f, 0.85f, 0.57f, 1.0f),  // Active grab
            ImVec4(0.90f, 0.92f, 0.95f, 1.0f)   // Text
        };
    }

    // Light theme
    inline SliderPalette LightSlider()
    {
        return {
            ImVec4(0.88f, 0.90f, 0.93f, 1.0f),  // Frame
            ImVec4(0.20f, 0.55f, 0.30f, 1.0f),  // Grab
            ImVec4(0.12f, 0.42f, 0.22f, 1.0f),  // Active grab
            ImVec4(0.12f, 0.14f, 0.17f, 1.0f)   // Text
        };
    }

    // Automatically detect the current theme
    inline bool IsDarkMode()
    {
        ImVec4 bg = ImGui::GetStyle().Colors[ImGuiCol_WindowBg];

        float brightness =0.299f * bg.x +0.587f * bg.y +0.114f * bg.z;

        return brightness < 0.5f;
    }

    inline SliderPalette GetCurrentPalette()
    {
        return IsDarkMode() ? NormalSlider() : LightSlider();
    }
    inline bool Float_Slider(const char* label,float* value,float min_value,float max_value)
    {
        auto palette = slider::GetCurrentPalette();

        // Apply palette
        slider::ApplySliderPalette(palette);

        // Frame hover and active colors
       // ImGui::PushStyleColor(ImGuiCol_FrameBgHovered,ImVec4(palette.frame.x * 1.12f,palette.frame.y * 1.12f,palette.frame.z * 1.12f,1.0f));
       // ImGui::PushStyleColor(ImGuiCol_FrameBgActive,ImVec4(palette.frame.x * 1.20f,palette.frame.y * 1.20f,palette.frame.z * 1.20f,1.0f));

        // Shape and dimensions
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 8.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 15.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(8.0f, 5.0f));

        bool changed = ImGui::SliderFloat(label,value,min_value,max_value);

        // Restore previous styles
        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(4);

        return changed;
    }
    inline bool Int_Slider(const char* label,int* value,int min_value,int max_value)
    {
        auto palette = slider::GetCurrentPalette();

        slider::ApplySliderPalette(palette);

        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered,ImVec4(palette.frame.x * 1.12f,palette.frame.y * 1.12f,palette.frame.z * 1.12f,1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive,ImVec4(palette.frame.x * 1.20f,palette.frame.y * 1.20f,palette.frame.z * 1.20f,1.0f));

        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 15.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 15.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(6.0f, 4.0f));

        bool changed = ImGui::SliderInt(label,value,min_value,max_value);

        ImGui::PopStyleVar(4);
        ImGui::PopStyleColor(6);

        return changed;
    }
}
// pop sabour