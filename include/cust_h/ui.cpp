#include "ui.h"
#include "brush.h"
#include "imgui.h"
#include "selection.h"
#include "file_dialog.h"
#include "texture.h"
#include "image.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstdint>
#include <string>
#include <cstring>
#include <iostream>
#include <cmath>
#include <vector>
#include "toolbar_icons.h"
#include "CME_GUI.h"
static bool        g_cmc_open  = false;   // بيتفتح من زرار CMC
static cme::ColorModel g_cmc_model = cme::RGB;    // الموديل المختار (بيفضل محفوظ بين الفتحات)
using cme::COLOR_MODEL_COUNT; 
// ---------- Globals ----------
static brush* p_brush = nullptr ;
static image* p_img = nullptr;               
static image*      g_img = nullptr;               // الصورة المفتوحة حالياً (البكسلات + المسار)
static Texture     g_tex;                         // نسختها على كارت الشاشة عشان تظهر
static std::string g_status = "No image loaded";  // رسالة الحالة
static const float PANEL_W = 400.0f;              // عرض لوحة الطبقات
static const float TOOLBAR_H = 90.0f;
static ImVec2 origin;

static Texture g_mask_tex;      // 3bSabour 
static Texture p_paint_layer;  // michael    
            // عرض لوحة الطبقات

static const ImGuiWindowFlags kFixedFlags = // تحملخصائص البرنامج 
    ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;




    static cmodel_changer g_cmc;          // نفس الكلاس اللي بيحول فعلاً
static image*         g_cmc_tmp = nullptr;   // نسخة للمعاينة بس، الأصل ما يتلمسش
static RawImageInput  g_cmc_src;

// ---------- Initialization ----------
static void init_ui()
{
    ImGuiStyle& style = ImGui::GetStyle();
    ImGuiIO& io = ImGui::GetIO();

    io.FontGlobalScale = 1.7f;  //  مسئول عن تكبير الخط بتاع البرنامج 
   ImGui::StyleColorsDark();   //  (Dark theme)

    style.Colors[ImGuiCol_WindowBg]  = 	ImVec4(0.071f, 0.075f, 0.078f, 1.0f); //R,G,B,A & The colors of windows
    style.Colors[ImGuiCol_ChildBg]   = ImVec4(0.18f, 0.18f, 0.18f, 1.0f); //  The colors of child windows
    style.Colors[ImGuiCol_PopupBg]   = ImVec4(0.14f, 0.14f, 0.15f, 1.0f); //The colors of Popups like open,file etc.
    style.Colors[ImGuiCol_MenuBarBg] = 	ImVec4(0.098f, 0.102f, 0.106f, 1.0f);//
    style.Colors[ImGuiCol_Text]      = 	ImVec4(0.749f, 0.749f, 0.749f, 1.0f); //The color of fonts (Black).
}

// ---------- Actions ----------
static void open_image()
{
    std::string path = open_file_dialog();                                // 1) المستخدم يختار الملف
    if (path.empty()) { std::cout << "error in path" << std::endl; return; }   // المستخدم لغى

    image* fresh = new image (path.c_str());
    //image* overlay = new image
    
                                   // 2) الكلاس يقرأ الملف ويطلّع البكسلات
    if (!fresh->is_loaded()) {                                           //    فشل؟ نسيب الصورة القديمة زي ما هي
        delete fresh;
        g_status = "Failed to load: " + path;
        return;
    }
    int hh = fresh->get_height();
    int ww = fresh->get_width();
    p_img = new image(hh,ww);
    delete g_img;                                                        // 3) امسح الصورة القديمة
    g_img = fresh;
    g_img->to_texture(g_tex);  // Abo Tarek
    g_img->to_texture(g_mask_tex,1);  //3bSabour  , the base for selection mask 
    
    p_img->to_texture(p_paint_layer);    //michael                              // 4) ارفعها للكارت (الـ texture بس)
    g_status = path;
    delete p_brush;
    p_brush= new brush(p_img); 
}
/**************Intlization of toolbar******************/
static bool Store_last_state_img = false;
 int Bright = 0;
 float contrast = 1;
 float Satration = 1;
 float Blur = 0;
 float  sharpen= 0;
 int  Edge_det= 0;

static int g_select_tool = -1;  //Which tool is select_the_shaped by index.

enum ToolId {
    //  Determine which buttom is pressed.
    TOOL_RESET, TOOL_CROP,
    TOOL_SELECT, TOOL_FILTERS,TOOL_RESIZE,TOOL_SLIDERS,TOOL_PAINT ,TOOL_TEXT ,TOOL_COLOR_MODEL // جديد
};
static bool slider_preview_pending()
{
    return Bright != 0 || contrast != 1 || Satration != 1 || Blur != 0;
}


int Save_Filter=-1;
static void cancel_filter_preview()
{
    if (Save_Filter != -1 || slider_preview_pending())
        g_img->cpy_current_ForSlider(true);   // نرجع للأصل (Slider)

    Save_Filter = -1;
    Bright    = 0;
    contrast  = 1;
    Satration = 1;
    Blur      = 0;
    Store_last_state_img = false;
}

static bool tool_button(const char* label, int id) // Draw & give buttons of toolbar a color when you press on it (green)
{
    bool select_the_shaped = (g_select_tool == id);

    if (select_the_shaped)
    {
        ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.20f, 0.32f, 0.13f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.25f, 0.40f, 0.16f, 1.0f));
    }
    else
    {
        ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.11f, 0.11f, 0.11f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.22f, 0.22f, 1.0f));
    }
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.25f, 0.40f, 0.16f, 1.0f));

    bool clicked = ImGui::Button(label, ImVec2(TOOLBAR_H + 20, TOOLBAR_H));

    ImGui::PopStyleColor(3);

    // خط أخضر أسفل الأداة المختارة
    if (select_the_shaped)
    {
        ImVec2 min = ImGui::GetItemRectMin();
        ImVec2 max = ImGui::GetItemRectMax();
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImVec2(min.x, max.y - 3.0f),
            ImVec2(max.x, max.y),
            IM_COL32(110, 210, 35, 255));
    }

    if (clicked) g_select_tool = id;     // الأداة دي بقت هي المختارة
    return clicked;
}

bool The_Last_Cpy_img=false;

 static int select_the_shap=-1;//For Selection
static void Draw_Test(); // test will be deleted 
static bool Draw_Buttoms_of_Filters();// test will be deleted 
static char Title_Left_window[20]=" ";// test will be deleted 

static bool show_warning = false;

static void tool_icon_button(ToolIcon icon, int id, const char* id_str, const char* tip, ImVec2 size)
{
    if (icon_button(id_str, icon, g_select_tool == id, tip, size, 30.0f))
        g_select_tool = id;      // tool_button update g_selected
}

static void draw_toolbar()
{
    ImGuiViewport* vp = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x, vp->WorkPos.y));
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x, TOOLBAR_H));

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 5.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.11f, 0.11f, 0.11f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Border,   ImVec4(0.20f, 0.20f, 0.20f, 1.0f));

    ImGui::Begin("##Toolbar", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);

    const float B = TOOLBAR_H - 16.0f;           // ارتفاع الزرار بعد الـ padding
    const ImVec2 sq(B, B);                        // زرار مربع
    const ImVec2 wide(B + 20.0f, B);              // زرار الأدوات

    // ---------------- File / Undo / Redo ----------------
    if (icon_button("##file", TI_IMAGE_ADD, false, "Open image", sq, 30.0f))
        open_image();
    ImGui::SameLine();

    if (icon_button("##undo", TI_UNDO, false, "Undo", sq, 30.0f) && g_img)
    {
        cancel_filter_preview();
        g_img->undo();
        p_img->undo();                // 3bSabour history Brush
        g_img->to_texture(g_tex);
        p_img->to_texture(p_paint_layer);  // 3bSabour history Brush
        g_img->to_texture(g_mask_tex, 1);
        g_img->cpy_current_ForSlider(false);
        The_Last_Cpy_img = false;

    }
    ImGui::SameLine();

    if (icon_button("##redo", TI_REDO, false, "Redo", sq, 30.0f) && g_img)
    {
        cancel_filter_preview();
        g_img->redo();
        p_img->redo();             // 3bSabour history Brush
        p_img->to_texture(p_paint_layer); // 3bSabour history Brush
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex, 1);
        g_img->cpy_current_ForSlider(false);
        The_Last_Cpy_img = false;
    }
    ImGui::SameLine();

    // ---------------- الأدوات ----------------
    if (icon_button_pal("##reset", TI_RESET, ui_colors::Danger(), false, "Reset", wide, 30.0f))
        {show_warning = true;
             
        } 
    ImGui::SameLine();

    if (icon_button("##crop", TI_CROP, g_select_tool == TOOL_CROP, "Crop", wide, 30.0f))
    {
        select_the_shap = 1;
        g_select_tool = TOOL_CROP;
        g_img->to_texture(g_mask_tex, 1);   
    }
    ImGui::SameLine();

    if (icon_button("##select", TI_SELECT_RECT, g_select_tool == TOOL_SELECT, "Select", wide, 30.0f))
    {
        strcpy(Title_Left_window, "Selection");
        g_select_tool = TOOL_SELECT;
    }
    ImGui::SameLine();

    if (icon_button("##filters", TI_FILTERS, g_select_tool == TOOL_FILTERS, "Filters", wide, 30.0f))
    {
        strcpy(Title_Left_window, "  Filter types");
        g_select_tool = TOOL_FILTERS;
    }
    ImGui::SameLine();

    if (icon_button("##resize", TI_RESIZE, g_select_tool == TOOL_RESIZE, "Resize", wide, 30.0f))
    {
        strcpy(Title_Left_window, "Resizing");
        g_select_tool = TOOL_RESIZE;
    }
    ImGui::SameLine();

    if (icon_button("##sliders", TI_SLIDERS, g_select_tool == TOOL_SLIDERS, "Sliders", wide, 30.0f))
    {
        strcpy(Title_Left_window, "Sliders");
        Store_last_state_img = false;
        g_select_tool = TOOL_SLIDERS;
    }
    ImGui::SameLine();
    
     if (icon_button("##Paint",TI_BRUSH, g_select_tool == TOOL_PAINT, "Paint", wide, 30.0f))
    {
        strcpy(Title_Left_window, "Paint");
        Store_last_state_img = false;
        g_select_tool = TOOL_PAINT;
    }
      ImGui::SameLine();
    
    if (icon_button("##colormodel", TI_COLOR_MODEL, g_cmc_open, "Color Model", wide, 30.0f))
{     
    strcpy(Title_Left_window, "Color Model");
    InvalidateCmcCache();
    g_cmc_open = true;
    g_select_tool = TOOL_COLOR_MODEL;
}

    ImGui::End();

    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(2);
}

     static void Draw_Warning_Popup();
      static bool Draw_Buttoms_of_select();
   static bool Draw_Buttoms_of_Resize();
   static bool Draw_Buttons_Crop();
   static bool Draw_Sliders();
   static bool Draw_paint();
   static bool Draw_Buttoms_of_Color_Model();
// ---------- Layers panel (شمال) ----------
       
   static int Num_clecked=0; 
   static int sel_x1=0,sel_x2=0,sel_y1=0,sel_y2=0;
   static float  g_scale = 1.0f; // لحفظ نسبة تصغير/تكبير الصورة
   static bool   g_image_hovered = false; // للتأكد إن الدوسة جوه الصورة مش على الزراير
  

   static void leave_filters_tool()   // To solve problem of didn't save
{
    if (Save_Filter != -1)
    {
        g_img->cpy_current_ForSlider(true);   // نرجع للأصل (Slider)
        g_img->to_texture(g_tex);
        Save_Filter = -1;
    }
    The_Last_Cpy_img = false;                 // المرة الجاية نعمل snapshot جديد للأصل
}
static void leave_sliders_tool()
{
    if (slider_preview_pending())
    {
        g_img->cpy_current_ForSlider(true);   // نرجع للأصل ونلغي المعاينة
        g_img->to_texture(g_tex);
    }
    Bright    = 0;
    contrast  = 1;
    Satration = 1;
    Blur      = 0;
    Store_last_state_img = false;
}
  
static void draw_layers_panel()
{        

    ImGuiViewport* vp = ImGui::GetMainViewport();

ImGui::SetNextWindowPos(
    ImVec2(
        vp->WorkPos.x,
        vp->WorkPos.y + TOOLBAR_H
    )
);

ImGui::SetNextWindowSize(
    ImVec2(
        PANEL_W,
        vp->WorkSize.y - TOOLBAR_H
    )
);

    // ألوان اللوحة دي بس (أسود مايل للرمادي زي VS Code)
    ImGui::PushStyleColor(ImGuiCol_WindowBg,      ImVec4(0.098f, 0.102f, 0.106f, 1.0f));  // #191A1B الخلفية
    ImGui::PushStyleColor(ImGuiCol_TitleBg,       ImVec4(0.098f, 0.102f, 0.106f, 1.0f));  // #191A1B العنوان
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, ImVec4(0.235f, 0.235f, 0.239f, 1.0f));  // نفس اللون لما تدوس عليها
    ImGui::PushStyleColor(ImGuiCol_Header,        ImVec4(0.173f, 0.176f, 0.180f, 1.0f));  // #2C2D2E الصف المحدد
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.235f, 0.235f, 0.239f, 1.0f));  // #3C3C3D لما الماوس فوقه
    ImGui::PushStyleColor(ImGuiCol_HeaderActive,  ImVec4(0.235f, 0.235f, 0.239f, 1.0f));  // #3C3C3D وقت الضغط

   static int prev_tool = -1;
if (prev_tool != g_select_tool)
{
    if (prev_tool == TOOL_FILTERS) leave_filters_tool();
    if (prev_tool == TOOL_SLIDERS) leave_sliders_tool();
}
prev_tool = g_select_tool;

    ImGui::Begin(Title_Left_window, nullptr, kFixedFlags);

    // ... باقي الكود زي ما هو (الـ Select_the_shapable بتاع الطبقات) ...

         
          if(g_select_tool==TOOL_FILTERS)  
             Draw_Buttoms_of_Filters();

        else if(g_select_tool==TOOL_SLIDERS) Draw_Sliders();

          else if(g_select_tool==TOOL_RESIZE) Draw_Buttoms_of_Resize();

          else if(g_select_tool==TOOL_SELECT) Draw_Buttoms_of_select();

          else if(g_select_tool==TOOL_CROP) Draw_Buttons_Crop();

          else if(g_select_tool==TOOL_PAINT) Draw_paint();

          else if(g_select_tool==TOOL_COLOR_MODEL) Draw_Buttoms_of_Color_Model();

            else strcpy(Title_Left_window," ");

    ImGui::End();

    ImGui::PopStyleColor(6);     // لازم الرقم = عدد الـ Push (6)
}

// ---------- Image view (النص) ----------
 

 void Draw_Rec(bool c_type = true) // We will use it in Draw_image_window for Select_the_shapion_Rec
 {
 ImDrawList* dl = ImGui::GetWindowDrawList();
    int g_color = c_type ? 255 : 0;
    int r_color = c_type ? 0  : 255;
            if (Num_clecked == 1)
            {
                ImVec2 p1(origin.x + sel_x1 * g_scale, origin.y + sel_y1 * g_scale);//  اداثيات النقطة الاولى الثابته
                ImVec2 p2 = ImGui::GetMousePos();
                dl->AddRect(p1, p2, IM_COL32(r_color, g_color, 0, 255), 0.0f, 0, 2.0f);
            }
       
            else if (Num_clecked == 2)
            {
                ImVec2 p1(origin.x + sel_x1 * g_scale, origin.y + sel_y1 * g_scale);
                ImVec2 p2(origin.x + sel_x2 * g_scale, origin.y + sel_y2* g_scale);
                dl->AddRect(p1, p2, IM_COL32(r_color, g_color, 0, 255), 0.0f, 0, 2.0f);
            }

 }

void Draw_circle()
{
    ImDrawList* dl = ImGui::GetWindowDrawList();

    if (Num_clecked == 1)
    {
        ImVec2 center(origin.x + sel_x1 * g_scale, origin.y + sel_y1 * g_scale); // المركز الثابت
        ImVec2 p2 = ImGui::GetMousePos(); // النقطة المتحركة مع الماوس

        int radius = std::hypot(p2.x - center.x, p2.y - center.y);
        dl->AddCircle(center, radius, IM_COL32(0, 255, 0, 255), 0, 2.0f);
    }
    else if (Num_clecked == 2)
    {
        ImVec2 center(origin.x + sel_x1 * g_scale, origin.y + sel_y1 * g_scale); // المركز الثابت
        ImVec2 p2(origin.x + sel_x2 * g_scale, origin.y + sel_y2* g_scale);     // النقطة المثبتة

        int radius = std::hypot(p2.x - center.x, p2.y - center.y);
        dl->AddCircle(center, radius, IM_COL32(0, 255, 0, 255), 0, 2.0f);
    }
}



//______________________________________________________
  // We will use it for polygon
      struct point
    {
       int x;
       int y;
       point(){x=0;y=0;}
       point(int Val1,int Val2  ){x=Val1 ; y=Val2;}
    };  
    vector<point> poly;
static void Draw_Polygon()
{
    if (poly.empty() || g_scale <= 0.0f) return;

    ImDrawList* dl = ImGui::GetWindowDrawList();
    ImU32 col = IM_COL32(0, 255, 0, 255);

    // 1) رسم الأضلاع بين النقط اللي اتضافت بالفعل
    for (size_t i = 0; i + 1 < poly.size(); i++)
    {
        ImVec2 p1(origin.x + poly[i].x * g_scale,     origin.y + poly[i].y * g_scale);
        ImVec2 p2(origin.x + poly[i + 1].x * g_scale, origin.y + poly[i + 1].y * g_scale);
        dl->AddLine(p1, p2, col, 2.0f);
    }

    // 2) خط لايف من آخر نقطة ضغطتها لحد مكان الماوس الحالي
    ImVec2 last_pt(origin.x + poly.back().x * g_scale, origin.y + poly.back().y * g_scale);
    ImVec2 mouse_pos = ImGui::GetMousePos();
    dl->AddLine(last_pt, mouse_pos, col, 2.0f);

    // 3) خط إرشادي من الماوس لأول نقطة لو بقوا 3 نقط أو أكتر
    if (poly.size() >= 3)
    {
        ImVec2 first_pt(origin.x + poly.front().x * g_scale, origin.y + poly.front().y * g_scale);
        dl->AddLine(mouse_pos, first_pt, IM_COL32(0, 255, 0, 120), 1.5f);
    }
}

/// zooming Sabour

static bool applay_polygon = 0;

static float zoom = 1.0f;
static float offsetX = 0.0f;
static float offsetY = 0.0f;

static void draw_image_window()
{
    ImGuiViewport* vp = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(
        ImVec2(
            vp->WorkPos.x + PANEL_W,
            vp->WorkPos.y + TOOLBAR_H
        )
    );

    ImGui::SetNextWindowSize(
        ImVec2(
            vp->WorkSize.x - PANEL_W,
            vp->WorkSize.y - TOOLBAR_H
        )
    );

    ImGui::Begin("Image", nullptr, kFixedFlags);

    if (g_tex.id)
    {

        // ---------------- IMAGE AREA ----------------

        ImVec2 avail = ImGui::GetContentRegionAvail();

        // Reserve space for status line
        avail.y -= ImGui::GetTextLineHeightWithSpacing();

        // Calculate original fit-to-window scale
        float base_scale = std::min(
            avail.x / g_tex.w,
            avail.y / g_tex.h
        );

        // Apply zoom
        float scale = base_scale * zoom;

        ImVec2 size(
            g_tex.w * scale,
            g_tex.h * scale
        );

        // Center image, then apply user movement
        ImVec2 cursor = ImGui::GetCursorPos();

        ImGui::SetCursorPos(
            ImVec2(
                cursor.x + (avail.x - size.x) * 0.5f + offsetX,
                cursor.y + (avail.y - size.y) * 0.5f + offsetY
            )
        );

        // Clip image and overlays to the image window's content area
        ImVec2 clip_min = ImGui::GetCursorScreenPos();

        ImVec2 window_pos = ImGui::GetWindowPos();
        ImVec2 window_size = ImGui::GetWindowSize();

        ImVec2 clip_max(
            window_pos.x + window_size.x,
            window_pos.y + window_size.y
        );

        ImGui::PushClipRect(clip_min, clip_max, true);

        // ---------------- MAIN IMAGE ----------------

        ImGui::Image(
            (ImTextureID)(intptr_t)g_tex.id,
            size
        );

        ImVec2 image_min = ImGui::GetItemRectMin();
        ImVec2 image_max = ImGui::GetItemRectMax();

        // Painting overlay
        ImGui::GetWindowDrawList()->AddImage(
            (ImTextureID)(intptr_t)p_paint_layer.id,
            image_min,
            image_max
        );

        // Selection overlay
        ImGui::GetWindowDrawList()->AddImage(
            (ImTextureID)(intptr_t)g_mask_tex.id,
            image_min,
            image_max
        );

        // ---------------- IMAGE INFORMATION ----------------

        origin = image_min;
        g_scale = scale;

        g_image_hovered = ImGui::IsItemHovered();

        // ---------------- SELECTION TOOLS ----------------

        if (
            g_select_tool == TOOL_SELECT ||
            g_select_tool == TOOL_CROP ||
            g_select_tool == TOOL_PAINT
        )
        {
            if (select_the_shap == 1)
                Draw_Rec();

            else if (select_the_shap == 10)
                Draw_Rec(false);

            else if (select_the_shap == 2)
                Draw_circle();

            else if (select_the_shap == 3)
                Draw_Polygon();
        }

        ImGui::PopClipRect();

        // ---------------- STATUS LINE ----------------

        ImGui::SetCursorPos(
            ImVec2(
                8,
                ImGui::GetWindowHeight() -
                ImGui::GetTextLineHeightWithSpacing()
            )
        );

        ImGui::Text(
            "%dx%d | %s",
            g_tex.w,
            g_tex.h,
            g_status.c_str()
        );
    }
    else
    {
        ImGui::Text("%s", g_status.c_str());
        ImGui::Text("File > Open (or Ctrl+O)");
    }

    ImGui::End();
}

/*         Zooming Sabour
static bool applay_polygon=0;


static void draw_image_window()
{
   ImGuiViewport* vp = ImGui::GetMainViewport();

ImGui::SetNextWindowPos(
    ImVec2(
        vp->WorkPos.x + PANEL_W,
        vp->WorkPos.y + TOOLBAR_H
    )
);

ImGui::SetNextWindowSize(
    ImVec2(
        vp->WorkSize.x - PANEL_W,
        vp->WorkSize.y - TOOLBAR_H
    )
);

ImGui::Begin("Image", nullptr, kFixedFlags);          

    if (g_tex.id)
    {
        // خلّي مكان لسطر الحالة تحت
        ImVec2 avail = ImGui::GetContentRegionAvail();
        avail.y -= ImGui::GetTextLineHeightWithSpacing(); //  بستيب مقدار سطر 

        float scale = std::min(avail.x / g_tex.w, avail.y / g_tex.h);
        ImVec2 size(g_tex.w * scale, g_tex.h * scale);

        // وسّط الصورة
        ImGui::SetCursorPos(ImVec2(
            ImGui::GetCursorPosX() + (avail.x - size.x) * 0.5f,
            ImGui::GetCursorPosY() + (avail.y - size.y) * 0.5f));

       
            ImGui::Image((ImTextureID)(intptr_t)g_tex.id, size);

            ImVec2 image_min = ImGui::GetItemRectMin();
            ImVec2 image_max = ImGui::GetItemRectMax();

            ImGui::GetWindowDrawList()->AddImage(           // michael painting
                (ImTextureID)(intptr_t)p_paint_layer.id,
                image_min,
                image_max
            );

            ImGui::GetWindowDrawList()->AddImage(           // 3bSabour  selection
                (ImTextureID)(intptr_t)g_mask_tex.id,
                image_min,
                image_max
            );

       origin = ImGui::GetItemRectMin();  //! 
       g_scale = scale;
       g_image_hovered = ImGui::IsItemHovered(); //  اتأكد اني جو حدود الصورة

if (g_select_tool == TOOL_SELECT||g_select_tool==TOOL_CROP||g_select_tool==TOOL_PAINT)   // رسم مستطيل مع الصورة 
        {        
            if(select_the_shap==1 )Draw_Rec();
            else if( select_the_shap == 10) Draw_Rec(false);
            else if(select_the_shap==2) Draw_circle();
            else if(select_the_shap==3);Draw_Polygon();

            
        }


        ImGui::SetCursorPos(ImVec2(8, ImGui::GetWindowHeight() - ImGui::GetTextLineHeightWithSpacing()));
        ImGui::Text("%dx%d  |  %s", g_tex.w, g_tex.h, g_status.c_str());
    }
    else
    {
        ImGui::Text("%s", g_status.c_str());
        ImGui::Text("File > Open  (or Ctrl+O)");
    }

    ImGui::End();
}
    */         // Zooming Sabour   


//   SubBottons

/********Test*********/
static void Draw_Test()
{
       ImGui::SetNextWindowPos(ImVec2(0,TOOLBAR_H+10));
       ImGui::SetNextWindowSize(ImVec2(PANEL_W, 300));
 ImGui::Begin(
    "My First Window" ,
    nullptr,
    kFixedFlags

);

    ImGui::Text("Hello! This is my first window.");

    if (ImGui::Button("Click Me"))
    {
        // هنا الكود اللي هيتنفذ لما تدوس على الزرار
    }

    ImGui::End();

}    
ImVec2 vertical_offset(ImVec2(0,30));

 static bool ApplyFilter=false;
 
  void run_pipeline(bool save)   // Helper function to apply filters 
    {         
        g_img->cpy_current_ForSlider(true);   // current = الأصل (مش آخر معاينة)
        if(save) g_img->store_state();        // الـ undo يرجع للأصل

        switch(Save_Filter)
        {
            case 0: g_img->apply_filter_without_saving(&image::Grayscale); break;
            case 1: g_img->apply_filter_without_saving(&image::Color_inversion); break;
            case 2: g_img->apply_filter_without_saving(&image::sepia); break;
            case 3: g_img->apply_filter_without_saving(&image::threshold); break;
            case 5: g_img->apply_filter_without_saving(&image::color_channel_isolation, 0); break;
            case 6: g_img->apply_filter_without_saving(&image::color_channel_isolation, 1); break;
            case 7: g_img->apply_filter_without_saving(&image::color_channel_isolation, 2); break;
            default: break;                   // -1 يعني مفيش فلتر
        }

        g_img->to_texture(g_tex);
    }

static bool Draw_Buttoms_of_Filters()
{         
     if(!g_img) return false;   

    if(!The_Last_Cpy_img)
    {
        g_img->cpy_current_ForSlider(false); // Slider = الأصل قبل أي فلتر
        The_Last_Cpy_img = true;
    }

    // بيبدأ من الأصل ويطبق الفلتر المختار + البرايتنس + الكونتراست مرة واحدة
    // save=true: بيحفظ الأصل في الـ undo قبل التطبيق
   

     ImGui::Dummy(vertical_offset);

    if(ImGui::Button("Save Filter", ImVec2(150, 50)))
    {
        bool changed = (Save_Filter != -1) || Bright != 0 || contrast != 1;
        if(changed)
        {   
            p_img->store_state();  
            run_pipeline(true);
            g_img->cpy_current_ForSlider(false); // Slider = النتيجة الجديدة (أساس للفلتر الجاي)
        }
        Save_Filter = -1;
    }

     ImGui::Dummy(vertical_offset);
    if(ImGui::Button("Grayscale", ImVec2(150, 50)))   { Save_Filter = 0; run_pipeline(false); }

     ImGui::Dummy(vertical_offset);
    if(ImGui::Button("Inversion", ImVec2(150, 50)))   { Save_Filter = 1; run_pipeline(false); }

     ImGui::Dummy(vertical_offset);
    if(ImGui::Button("Sepia", ImVec2(150, 50)))       { Save_Filter = 2; run_pipeline(false); }

     ImGui::Dummy(vertical_offset);
    if(ImGui::Button("threshold", ImVec2(150, 50)))   { Save_Filter = 3; run_pipeline(false); }

     ImGui::Dummy(vertical_offset);
    if(ImGui::Button("R_color_Iso", ImVec2(150, 50))) { Save_Filter = 5; run_pipeline(false); }

     ImGui::Dummy(vertical_offset);
    if(ImGui::Button("G_color_Iso", ImVec2(150, 50))) { Save_Filter = 6; run_pipeline(false); }

     ImGui::Dummy(vertical_offset);
    if(ImGui::Button("B_color_Iso", ImVec2(150, 50))) { Save_Filter = 7; run_pipeline(false); }

    return true;
}

static bool Draw_Buttoms_of_Resize()
{             
     if(!g_img) return false;

      ImGui::Dummy(vertical_offset);// Vertical space 
    
      // zooming sabour
    ImGui::SliderFloat("Zoom", &zoom, 0.25f, 4.0f, "%.2fx");

        ImGui::Dummy(vertical_offset);

        if (ImGui::Button("Reset Zoom"))
        {
            zoom = 1.0f;
            offsetX = 0.0f;
            offsetY = 0.0f;
        }

        ImGui::Dummy(vertical_offset);

        if (ImGui::Button("Up")) offsetY += 30.0f;
        ImGui::SameLine();

        if (ImGui::Button("Down")) offsetY -= 30.0f;

        ImGui::Dummy(vertical_offset);

        if (ImGui::Button("Left")) offsetX += 30.0f;
        ImGui::SameLine();

        if (ImGui::Button("Right")) offsetX -= 30.0f;

        // zooming sabour
        ImGui::Dummy(vertical_offset);
        
    if(ImGui::Button("V mirror",ImVec2(150,50)))
     {            
        g_img->V_Mirror_gui();
        p_img->V_Mirror_gui();                      // 3bSabour history Brush
        p_img->update_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->update_texture(g_tex);
        g_img->update_texture(g_mask_tex,1);

     }
      ImGui::Dummy(vertical_offset);
     if(ImGui::Button("H mirror",ImVec2(150,50)))
     { 
        g_img->H_Mirror_gui();
        p_img->H_Mirror_gui();                      // 3bSabour history Brush
        p_img->update_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->update_texture(g_tex);
        g_img->update_texture(g_mask_tex,1);

     }

      ImGui::Dummy(vertical_offset);// Vertical space

     if(ImGui::Button("Rotate 90 cw",ImVec2(200,50)))
     {
            p_img->Rotate(1);       // 3bSabour history Brush
            g_img->Rotate(1);
            // g_img->swapp();
        p_img->to_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex,1);

     }
      ImGui::Dummy(vertical_offset);// Vertical space


 if(ImGui::Button("Rotate 90 ccw",ImVec2(200,50)))
     {
        p_img->Rotate(0);            // 3bSabour history Brush
          g_img->Rotate(0);
        p_img->to_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->to_texture(g_tex);
          g_img->to_texture(g_mask_tex,1);

     }

          return true;

}
  
    
// We will use it for selection of Rec & cir
   bool Take_Two_pos()
   {
            if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&Num_clecked<3&& g_image_hovered)
            {   Num_clecked++;
            ImVec2 mousePos = ImGui::GetMousePos();

            if(Num_clecked==1)
            {
                    sel_x1 = (int)((mousePos.x - origin.x) / g_scale);
                    sel_y1 = (int)((mousePos.y - origin.y) / g_scale);
              std::cout<<"done pos 1"<<std::endl;
            }
             else if(Num_clecked==2)
             {
              sel_x2 = (int)((mousePos.x - origin.x) / g_scale);
                    sel_y2= (int)((mousePos.y - origin.y) / g_scale);
              std::cout<<"done pos 2"<<std::endl; 
              Num_clecked=0;
              return true; 
             }
            }
            return false;  

   }     
   
   bool Take_One_pos() 
   {
                           if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)&& g_image_hovered)
    {
                ImVec2 mousePos = ImGui::GetMousePos();
            
                    sel_x1 = (int)((mousePos.x - origin.x) / g_scale);
                    sel_y1 = (int)((mousePos.y - origin.y) / g_scale);
              std::cout<<"done pos "<<Num_clecked<<std::endl;
               return true;
    }  
    return false;

   }

   int tolerance=25;
   static bool show_mask = false;
static bool Draw_Buttoms_of_select()
{               
     if(!g_img) return false;

    ImGui::Dummy(vertical_offset);// Vertical space 

    ImGui::BeginDisabled( ! g_img->selection_is_applied() );

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.5f, 0.0f, 0.0f, 1.0f));
    
        if(ImGui::Button("Cancel Selection",ImVec2(300,50)))
             {       
                  g_img->set_selection();
                  g_img->to_texture(g_tex);
                  Num_clecked=0;
                  g_img->to_texture(g_mask_tex,1);
                  show_mask = false;
             }
    ImGui::PopStyleColor();

             ImGui::Dummy(vertical_offset);// Vertical space 
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.0f, 0.36f, 1.0f));

    if(ImGui::Button("UnSelect Area",ImVec2(300,50))||select_the_shap==10)
     {              
         select_the_shap=10;
          if(Take_Two_pos()) 
         {
            {g_img->erase_rec(sel_x1,sel_y1,sel_x2,sel_y2); }
            g_img->to_texture(g_mask_tex,1);
         }
    }

    ImGui::PopStyleColor();
    ImGui::EndDisabled();

            ImGui::Dummy(vertical_offset);  

    if(ImGui::Button("Rectangle",ImVec2(150,50))||select_the_shap==1)
     {               
         select_the_shap=1;
          if(Take_Two_pos()) 
         {
            g_img->rec_selection(sel_x1,sel_y1,sel_x2,sel_y2); 
            g_img->to_texture(g_mask_tex,1);
         }
    }
    
     ImGui::Dummy(vertical_offset);

     if(ImGui::Button("Circle",ImVec2(150,50))||select_the_shap==2)
     {     
         select_the_shap=2;
                     
         if(Take_Two_pos()) 
         {
            g_img->circle_selection(sel_x1,sel_y1,sel_x2,sel_y2);
            g_img->to_texture(g_mask_tex,1);
           
         }
         

     }
       ImGui::Dummy(vertical_offset);

     if(ImGui::Button("Polygon",ImVec2(150,50))||select_the_shap==3)
     {     
         select_the_shap=3;
          static  bool isDone = false;
        if(ImGui::IsMouseClicked(ImGuiMouseButton_Right))
                   {    
                       isDone = true;
                    g_img->polygon_selection();
                      poly.clear();       // Stop drawing the lines
                    Num_clecked = 0;
                    g_img->to_texture(g_mask_tex,1);
                   }

         if(Take_One_pos())
         {
            if( isDone ) { isDone = false ; g_img->clear_polygon();}
              poly.push_back(point(sel_x1,sel_y1));
             g_img->add_point(sel_x1,sel_y1);
         }

     
    
}
     
    ImGui::Dummy(vertical_offset);

    if( ! g_img->selection_is_applied() )
    {
        ImGui::BeginDisabled();
    }

        if (show_mask)
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.4f, 0.0f, 1.0f));  // color green
        else
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.4f, 0.0f, 0.0f, 1.0f));  // color red
            
        if(ImGui::Button(show_mask ? "Show Mask" : "Hide Mask" , ImVec2(300,50) ) )
             {       
                if(show_mask) { g_img-> show_selection(); }
                else          { g_img-> hide_selection(); }
                show_mask = !show_mask;
                g_img->to_texture(g_mask_tex,1);           //3bSabour
             }
        
        ImGui::PopStyleColor();

        ImGui::Dummy(vertical_offset);
        
        if(ImGui::Button("Reverse Selection",ImVec2(300,50)))
                {       
                    g_img->reverse_selection();                  //3bSabour
                    g_img->to_texture(g_mask_tex,1);
                } 

            ImGui::Dummy(vertical_offset);

            if(ImGui::Button("Remove not Selected",ImVec2(300,50)))
            {       
                g_img->remove_not_selected();                  //3bSabour
                g_img->update_texture(g_tex);
                g_img->to_texture(g_mask_tex,1);
            } 

    
    if( !g_img->selection_is_applied() )
    {
        ImGui::EndDisabled();
    }
        
             ImGui::Dummy(vertical_offset);
             ImGui::Dummy(vertical_offset);

                  if(ImGui::SliderInt("Tolerance",&tolerance,3,100))
              {
                        

              }  
              ImGui::Dummy(vertical_offset);


               if(ImGui::Button("Narrow Magic wand",ImVec2(300,50))||select_the_shap==4)
             {   select_the_shap=4;  
                
                    
                  if(Take_One_pos())
                  {

                      g_img->narrow_magic_wand(sel_x1,sel_y1,tolerance);
                      g_img->to_texture(g_tex);
                       g_img->to_texture(g_mask_tex,1);
                      
                  }
      


            } 
            ImGui::Dummy(vertical_offset);

                if(ImGui::Button("Broad Magic wand",ImVec2(300,50))||  select_the_shap==6)
             {    select_the_shap=6;
                       
                    
                
                 if(Take_One_pos())
                  {

                      g_img->broad_magic_wand(sel_x1,sel_y1,tolerance);
                      g_img->to_texture(g_tex);
                       g_img->to_texture(g_mask_tex,1);
                     
                  }
      
            } 

          return true;

}




static void Draw_Warning_Popup() // Warning message 
{    
     if(!g_img) return ;

    if (!show_warning) return;

    ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(vp->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(420.0f, 0.0f), ImGuiCond_Appearing);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_AlwaysAutoResize;

    if (ImGui::Begin("Warning", &show_warning, flags))
    {
        ImGui::Text("Are you sure you want to RESET all changes?");
        ImGui::Text("Unsaved changes will be lost.");
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        if (ImGui::Button("Yes", ImVec2(140.0f, 50.0f)))
        {
            if (g_img)
            {   
                zoom = 1.0f;
                offsetX = 0.0f;
                offsetY = 0.0f;
                p_img->set_selection();      
                p_img->remove_changes();             // 3bSabour history Brush  
                p_img->set_selection();
                p_img->to_texture(p_paint_layer);      // 3bSabour history Brush 

                g_img->set_selection();
                g_img->remove_changes();  
                g_img->set_selection();
                g_img->to_texture(g_mask_tex, 1);   // 3bSabour
                g_img->to_texture(g_tex);
                g_img->cpy_current_ForSlider(false);
                The_Last_Cpy_img = false;
                Store_last_state_img = false;
                Save_Filter = -1;
                show_mask = false;
            }
            show_warning = false;
        }

        ImGui::SameLine();

        if (ImGui::Button("Cancel", ImVec2(140.0f, 50.0f)))
        {
            show_warning = false;
        }
    }
    ImGui::End();
}


// يحول enum الـ UI لقيم cmodel_changer (CMYK مش مدعوم)
static int to_cmc_state(cme::ColorModel m)
{
    switch (m) {
        case cme::RGB:   return ::RGB;
        case cme::YUV:   return ::YUV;
        case cme::HSV:   return ::HSV;
        case cme::OKLCH: return ::OKLCH;
        case cme::LAB:   return ::LAB;
        default:         return -1;
    }
}

// يعمل نسخة من الصورة، يحولها بـ cmodel_changer، ويجهز مصدر المعاينة
static void refresh_cmc_preview()
{
    const int st = to_cmc_state(g_cmc_model);
    if (!g_img || st < 0) return;

    image* fresh = g_img->make_copy();
    g_cmc.convert_to_model(fresh, st);   // التحويل الحقيقي
    fresh->state_from_pix();

    delete g_cmc_tmp;
    g_cmc_tmp = fresh;

    g_cmc_src.pixels   = g_cmc_tmp->get_pixels();
    g_cmc_src.width    = g_cmc_tmp->get_width();
    g_cmc_src.height   = g_cmc_tmp->get_height();
    g_cmc_src.channels = 4;
    g_cmc_src.label    = "ch";

    InvalidateCmcCache();
}

// Save: يحول الصورة الأصلية بنفس cmodel_changer ويكتب النتيجة في الـ undo
static void apply_cmc_to_main(cme::ColorModel m)
{
    const int st = to_cmc_state(m);
    if (!g_img || st < 0) return;

    p_img->store_state();
    g_img->store_state();

    g_img->pix_from_state();          // pix لازم يطابق current_state قبل التحويل
    g_cmc.convert_to_model(g_img, st);
    g_img->state_from_pix();

    g_img->to_texture(g_tex);
    g_img->to_texture(g_mask_tex, 1);
    g_img->cpy_current_ForSlider(false);
    The_Last_Cpy_img     = false;
    Store_last_state_img = false;

    g_status = std::string("Color model: ") + ColorModelName(m);
}

// نافذة المعاينة: Cancel مش محتاج أي undo لأن الأصل ما اتغيرش
static void draw_cmc_window()
{
    if (!g_cmc_open) return;

    ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + PANEL_W + 40.0f,
                                   vp->WorkPos.y + TOOLBAR_H + 40.0f), ImGuiCond_Appearing);
    ImGui::SetNextWindowSize(ImVec2(920.0f, 560.0f), ImGuiCond_Appearing);

    if (ImGui::Begin("CMC Preview", &g_cmc_open, ImGuiWindowFlags_NoCollapse))
    {
        const ImVec2 avail = ImGui::GetContentRegionAvail();
        const ImVec2 area(avail.x, avail.y - 45.0f);

        if (g_cmc_tmp)
            DrawCmcPreview(g_cmc_src, g_cmc_model, area);
        else
            ImGui::TextUnformatted("No image loaded");

        ImGui::Separator();

        const float btnW = 120.0f, btnH = 32.0f;
        const float totalW = btnW * 2.0f + ImGui::GetStyle().ItemSpacing.x;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x - totalW);

        if (ImGui::Button("Save", ImVec2(btnW, btnH))) {
            apply_cmc_to_main(g_cmc_model);
            g_cmc_open = false;
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(btnW, btnH)))
            g_cmc_open = false;
    }
    ImGui::End();
}


// ---------- Entry (بتتنادى كل فريم من enviro.cpp) ----------
void draw_ui()
{   
    float size=50.0f;
    static bool ready = false;
    if (!ready) { init_ui(); ready = true; }   // مرة واحدة بس

    
     draw_toolbar();
    draw_layers_panel();
    draw_image_window();
    draw_cmc_window(); 
    Draw_Warning_Popup();
    // draw_cmc_modal();          // لازم تكون هنا، برا أي Begin

//    Draw_Test();
   
}

 


static  float finalVal=-1;
 int indexToSlid=-1;

static bool Draw_Sliders()
{                  
     if(!g_img) return false;

    if(!Store_last_state_img)
    {    g_img->cpy_current_ForSlider(false);
         Store_last_state_img=true;
    }

     ImGui::Dummy(vertical_offset);

    
     if( centered_button("Save", ImVec2(150, 45), ui_colors::Blue()))
    {       
            
                g_img->cpy_current_ForSlider(true); // Current=Slider

switch (indexToSlid)
{
    case 0:
        p_img->store_state();                     // 3bSabour history Brush
        g_img->apply_filter(&image::Brightness,finalVal);
        finalVal=0;
        break;

    case 1:
        p_img->store_state();                 // 3bSabour history Brush
       g_img->apply_filter(&image::contrast,finalVal);
       finalVal=1;
        break;

    case 2:
        p_img->store_state();                 // 3bSabour history Brush
        g_img->apply_filter(&image::saturation,finalVal);
        finalVal=1;
        break;

    case 3:
        p_img->store_state();             // 3bSabour history Brush
       g_img->apply_filter(&image::Blur,finalVal);
       finalVal=0;
        break;

    case 4:
        p_img->store_state();                 // 3bSabour history Brush
       g_img->apply_filter(&image::Sharpen,sharpen);
       finalVal=0;
        break;

    case 5:
        p_img->store_state();                         // 3bSabour history Brush
         g_img->apply_filter(&image::Edge_detection,Edge_det);
       finalVal=0;
        break;

    case 6:
        // الحالة 6
        break;

    case 7:
        // الحالة 7
        break;

    default:
        // لو القيمة بره 0..7
        break;
}
            
           Bright=0;
           contrast=1;
           contrast=1;
           Satration=1;
           sharpen=0;
         g_img->to_texture(g_tex); 
         p_img->to_texture(p_paint_layer);        // 3bSabour history Brush
        //  w=false;   
         g_img->cpy_current_ForSlider(false); //Slider=current

    }  
      
    
     ImGui::Dummy(vertical_offset);

   if(ImGui::SliderInt("Brightness",&Bright,-255,255))
{                indexToSlid=0;
               
    finalVal=Bright;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::Brightness,Bright);
   g_img->to_texture(g_tex);  

}      

    ImGui::Dummy(vertical_offset);
    
   if(ImGui::SliderFloat("contrast",&contrast,0.0,3.0))
{                 
                 indexToSlid=1;
    finalVal=contrast;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::contrast,contrast);
   g_img->to_texture(g_tex);

}       
   ImGui::Dummy(vertical_offset);
    
   if(ImGui::SliderFloat("saturation",&Satration,0.0,3.0))
{                 
                 indexToSlid=2;
    finalVal=Satration;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::saturation,Satration);
   g_img->to_texture(g_tex);

}      
    ImGui::Dummy(vertical_offset);

    
   if(ImGui::SliderFloat("Blur",&Blur,1,25))
{                 
                 indexToSlid=3;
    finalVal=Satration;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::Blur,Blur);
   g_img->to_texture(g_tex);

}  
 ImGui::Dummy(vertical_offset);

   if(ImGui::SliderFloat("Sharpen",&sharpen,0.0,3.0))
{                 
                 indexToSlid=4;
    finalVal=sharpen;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::Sharpen,sharpen);
   g_img->to_texture(g_tex);

}     
   
ImGui::Dummy(vertical_offset);
   if(ImGui::SliderInt("Edge detection",&Edge_det,0,60))
{                 
                 indexToSlid=5;
    finalVal=Edge_det;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::Edge_detection,Edge_det);
   g_img->to_texture(g_tex);

} 
   
          return true;

}
  
static bool Draw_Buttons_Crop()
{               
        
     if(!g_img) return false;

      ImGui::Dummy(vertical_offset);
     if(ImGui::Button("Crop_Rect",ImVec2(150,50))||select_the_shap==1)
     {  select_the_shap=1;
        if(Take_Two_pos())
        {
            g_img->Crop(sel_x1,sel_y1,sel_x2,sel_y2);
            p_img->Crop(sel_x1,sel_y1,sel_x2,sel_y2);
            p_img->to_texture(p_paint_layer);
            g_img->to_texture(g_tex);
             g_img->to_texture(g_mask_tex, 1);   
        }

     }

  
          return true;

}
static bool Draw_paint()
{              
        
     if(!g_img) return false;

      ImGui::Dummy(vertical_offset);

     if(ImGui::Button("Draw Circle",ImVec2(150,50))||select_the_shap==2)
     {
              select_the_shap=2;
        if(Take_Two_pos())
        {         
           p_img->store_state();          // 3bSabour history Brush
           g_img->store_state();            // 3bSabour history Brush
            p_brush->Draw_Circle(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
         
             
        }


     }
     ImGui::Dummy(vertical_offset);

     if(ImGui::Button("Draw Line",ImVec2(150,50))||select_the_shap==3)
     {
              select_the_shap=3;
        if(Take_Two_pos())
        {         
           p_img->store_state();              // 3bSabour history Brush
           g_img->store_state();                // 3bSabour history Brush
            p_brush->draw_line(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
         
             
        }


     }

  
          return true;

}
  

// static bool Draw_Buttoms_of_Color_Model()
// {
//     if (!g_img) return false;

//     const float spacing = ImGui::GetStyle().ItemSpacing.x;
//     const float btnW = 100.0f;
//     const float btnH = 40.0f;

//     for (int i = 0; i < COLOR_MODEL_COUNT; ++i)
//     {
//         if (i % 3 != 0) ImGui::SameLine();

//         const bool selected = (g_cmc_model == (cme::ColorModel)i);
//         ImGui::PushID(i);
//         if (palette_button(ColorModelName((cme::ColorModel)i), ImVec2(btnW, btnH),
//                            selected ? ui_colors::Selected() : ui_colors::Normal()))
//         {
//             g_cmc_model = (cme::ColorModel)i;
//             g_cmc_open  = true;        // يفتح النافذة
//         }
//         ImGui::PopID();
//     }

//     return true;
// }

// أزرار اللوحة: تختار الموديل وتفتح النافذة
static bool Draw_Buttoms_of_Color_Model()
{
    if (!g_img) return false;

    for (int i = 0; i < COLOR_MODEL_COUNT; ++i)
    {
        if (i % 3 != 0) ImGui::SameLine();

        const bool selected = (g_cmc_model == (cme::ColorModel)i);
        ImGui::PushID(i);
        if (palette_button(ColorModelName((cme::ColorModel)i), ImVec2(100.0f, 40.0f),
                           selected ? ui_colors::Selected() : ui_colors::Normal()))
        {
            g_cmc_model = (cme::ColorModel)i;
            if (to_cmc_state(g_cmc_model) >= 0) {   // CMYK مش مدعوم لسه
                refresh_cmc_preview();
                g_cmc_open = true;
            }
        }
        ImGui::PopID();
    }
    return true;
}