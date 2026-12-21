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
    TI_SAVE,     
    TI_SAVE_AS       // حفظ الصورة (Floppy Disk)
};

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

namespace ui_colors {

// الزرار العادي (الأدوات اللي مش مختارة)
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

} // namespace tbicons

// ---------------------------------------------------------------------
//  ارسم أيقونة في أي مكان
// ---------------------------------------------------------------------
inline void draw_tool_icon(ImDrawList* dl, ToolIcon icon, ImVec2 center, float size, ImU32 col)
{
    tbicons::Ctx k{ dl, center, size, col, (size * 0.075f < 1.5f) ? 1.5f : size * 0.075f };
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