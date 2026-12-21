#include "ui.h"
#include "ui_state.h"
#include "ui_buttons.h"
#include "ui_shapes.h"
#include "brush.h"
#include "imgui.h"
#include "selection.h"
#include "file_dialog.h"
#include "texture.h"
#include "image.h"
#include "cmodel_changer.h"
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
#include "save.h"
using cme::COLOR_MODEL_COUNT;


#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
static float blur = 0.0f;
 bool theme_flag = true;


void ApplyTheme(bool dark)
{
    ImGuiStyle& style = ImGui::GetStyle();
    if (dark)
    {
        ImGui::StyleColorsDark();
        style.Colors[ImGuiCol_WindowBg]      = ImVec4(0.071f, 0.075f, 0.078f, 1.0f);
        style.Colors[ImGuiCol_ChildBg]       = ImVec4(0.180f, 0.180f, 0.180f, 1.0f);
        style.Colors[ImGuiCol_PopupBg]       = ImVec4(0.140f, 0.140f, 0.150f, 1.0f);
        style.Colors[ImGuiCol_MenuBarBg]     = ImVec4(0.098f, 0.102f, 0.106f, 1.0f);
        style.Colors[ImGuiCol_TitleBg]       = ImVec4(0.098f, 0.102f, 0.106f, 1.0f);
        style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.235f, 0.235f, 0.239f, 1.0f);
        style.Colors[ImGuiCol_Header]        = ImVec4(0.173f, 0.176f, 0.180f, 1.0f);
        style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.235f, 0.235f, 0.239f, 1.0f);
        style.Colors[ImGuiCol_HeaderActive]  = ImVec4(0.235f, 0.235f, 0.239f, 1.0f);
        style.Colors[ImGuiCol_Border]        = ImVec4(0.200f, 0.200f, 0.200f, 1.0f);
        style.Colors[ImGuiCol_Text]          = ImVec4(0.850f, 0.850f, 0.850f, 1.0f);
    }
    else
    {
        ImGui::StyleColorsLight();
        style.Colors[ImGuiCol_WindowBg]      = ImVec4(0.960f, 0.965f, 0.975f, 1.0f);
        style.Colors[ImGuiCol_ChildBg]       = ImVec4(1.000f, 1.000f, 1.000f, 1.0f);
        style.Colors[ImGuiCol_PopupBg]       = ImVec4(1.000f, 1.000f, 1.000f, 1.0f);
        style.Colors[ImGuiCol_MenuBarBg]     = ImVec4(0.920f, 0.925f, 0.935f, 1.0f);
        style.Colors[ImGuiCol_TitleBg]       = ImVec4(0.900f, 0.910f, 0.925f, 1.0f);
        style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.820f, 0.840f, 0.870f, 1.0f);
        style.Colors[ImGuiCol_Header]        = ImVec4(0.860f, 0.880f, 0.910f, 1.0f);
        style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.780f, 0.820f, 0.880f, 1.0f);
        style.Colors[ImGuiCol_HeaderActive]  = ImVec4(0.720f, 0.770f, 0.850f, 1.0f);
        style.Colors[ImGuiCol_Border]        = ImVec4(0.780f, 0.780f, 0.800f, 1.0f);
        style.Colors[ImGuiCol_Text]          = ImVec4(0.100f, 0.100f, 0.120f, 1.0f);
    }
}

void get_saved_image(unsigned char*& image_data)
{
    const int w = g_img->get_width();
        const int h = g_img->get_height();
        const int size = w * h * 4; // Assuming 4 channels (RGBA)
        image_data = new unsigned char[size];
        const bool has_paint = (p_img && p_img->current_state && p_img->get_width() == w && p_img->get_height() == h);

        if (has_paint) {
            for (int i = 0; i < size; i += 4) {
                float a_up   = p_img->current_state[i + 3] / 255.0f;
                float a_down = g_img->current_state[i + 3] / 255.0f;
                float a_out  = a_up + a_down * (1.0f - a_up);

                if (a_out > 0.0001f) {
                    image_data[i]     = static_cast<unsigned char>((p_img->current_state[i]     * a_up + g_img->current_state[i]     * a_down * (1.0f - a_up)) / a_out);
                    image_data[i + 1] = static_cast<unsigned char>((p_img->current_state[i + 1] * a_up + g_img->current_state[i + 1] * a_down * (1.0f - a_up)) / a_out);
                    image_data[i + 2] = static_cast<unsigned char>((p_img->current_state[i + 2] * a_up + g_img->current_state[i + 2] * a_down * (1.0f - a_up)) / a_out);
                    image_data[i + 3] = static_cast<unsigned char>(a_out * 255.0f);
                } else {
                    image_data[i]     = 0;
                    image_data[i + 1] = 0;
                    image_data[i + 2] = 0;
                    image_data[i + 3] = 0;
                }
            }
        } else {
            std::copy(g_img->current_state, g_img->current_state + size, image_data);
        }
}



// ---------- Globals المشتركة (معرّفة هنا، و extern في ui_state.h) ----------
std::string save_path = "";             // مسار آخر حفظ للصورة (لو المستخدم ضغط Save)
int save_type= png;
image*  g_img = nullptr;               // الصورة المفتوحة حالياً (البكسلات + المسار)
image*  p_img = nullptr;
brush*  p_brush = nullptr;
Texture g_tex;                         // نسختها على كارت الشاشة عشان تظهر
Texture g_mask_tex;                    // 3bSabour
Texture p_paint_layer;                 // michael
ImVec2  origin;
ImVec2  vertical_offset(ImVec2(0, 30));

int    select_the_shap = -1;           // For Selection
int    Num_clecked = 0;
int    sel_x1 = 0, sel_x2 = 0, sel_y1 = 0, sel_y2 = 0;
float  g_scale = 1.0f;                 // لحفظ نسبة تصغير/تكبير الصورة
bool   g_image_hovered = false;        // للتأكد إن الدوسة جوه الصورة مش على الزراير

bool  The_Last_Cpy_img = false;
bool  Store_last_state_img = false;
int   Save_Filter = -1;
int   Bright = 0;
float contrast = 1;
float Satration = 1;
float Blur = 0;
float sharpen = 0;
int   Edge_det = 0;
int   Pixel_Art = 1;
int   pixlate   = 2;
bool Reset_The_Shape=false;

// __For zoom___
 float zoom = 1.0f;
 float offsetX = 0.0f;
float offsetY = 0.0f;


bool            g_cmc_open  = false;   // بيتفتح من زرار CMC
cme::ColorModel g_cmc_model = cme::RGB; // الموديل المختار (بيفضل محفوظ بين الفتحات)

// ---------- Local to ui.cpp ----------
static std::string g_status = "No image loaded";  // رسالة الحالة
static const float PANEL_W = 400.0f;              // عرض لوحة الطبقات
static const float TOOLBAR_H = 90.0f;
static const ImGuiWindowFlags kFixedFlags =       // تحملخصائص البرنامج
    ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;

static cmodel_changer g_cmc;             // نفس الكلاس اللي بيحول فعلاً
static image*         g_cmc_tmp = nullptr;   // نسخة للمعاينة بس، الأصل ما يتلمسش
static RawImageInput  g_cmc_src;

 int g_select_tool = -1;          // Which tool is select_the_shaped by index.
static bool show_warning = false;
static char Title_Left_window[20] = " ";
static bool applay_polygon = 0;
static bool ApplyFilter = false;

enum ToolId {
    //  Determine which buttom is pressed.
    TOOL_RESET, TOOL_CROP,
    TOOL_SELECT, TOOL_FILTERS, TOOL_RESIZE, TOOL_SLIDERS, TOOL_PAINT, TOOL_TEXT, TOOL_COLOR_MODEL
    ,TOOL_SAVE,TOOL_THEME // جديد
};

// ---------- Initialization ----------
void init_ui()
{
    ImGuiStyle& style = ImGui::GetStyle();
    ImGuiIO& io = ImGui::GetIO();

    io.FontGlobalScale = 1.7f;  //  مسئول عن تكبير الخط بتاع البرنامج
    ImGui::StyleColorsDark();   //  (Dark theme)

    style.Colors[ImGuiCol_WindowBg]  = ImVec4(0.071f, 0.075f, 0.078f, 1.0f); //R,G,B,A & The colors of windows
    style.Colors[ImGuiCol_ChildBg]   = ImVec4(0.18f, 0.18f, 0.18f, 1.0f);    //  The colors of child windows
    style.Colors[ImGuiCol_PopupBg]   = ImVec4(0.14f, 0.14f, 0.15f, 1.0f);    //The colors of Popups like open,file etc.
    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.098f, 0.102f, 0.106f, 1.0f);
    style.Colors[ImGuiCol_Text]      = ImVec4(0.749f, 0.749f, 0.749f, 1.0f); //The color of fonts (Black).
}

// ---------- Actions ----------
void open_image()
{
    std::string path = open_file_dialog();                                // 1) المستخدم يختار الملف
    if (path.empty()) { std::cout << "error in path" << std::endl; return; }   // المستخدم لغى
    image* fresh = new image(path.c_str());

    // 2) الكلاس يقرأ الملف ويطلّع البكسلات
    if (!fresh->is_loaded()) {                                           //    فشل؟ نسيب الصورة القديمة زي ما هي
        delete fresh;
        g_status = "Failed to load: " + path;
        return;
    }
    int hh = fresh->get_height();
    int ww = fresh->get_width();
    delete p_img;
    p_img = new image(hh, ww);
    delete g_img;                                                        // 3) امسح الصورة القديمة
    g_img = fresh;
    g_img->to_texture(g_tex);  // Abo Tarek
    g_img->to_texture(g_mask_tex, 1);  //3bSabour  , the base for selection mask

    p_img->to_texture(p_paint_layer);    //michael                         // 4) ارفعها للكارت (الـ texture بس)
    g_status = path;
    delete p_brush;
    p_brush = new brush(p_img);
    g_img->remove_changes();           // Michael thoughts , date : 20/12/2026 1:51 AM
    p_img->remove_changes();
}

/**************Intlization of toolbar******************/
static bool slider_preview_pending()
{
    return Bright != 0 || contrast != 1 || Satration != 1 || Blur != 0||pixlate!=2||Pixel_Art !=1||Edge_det!=0;
}

void cancel_filter_preview()
{
    if (g_img && (Save_Filter != -1 || slider_preview_pending()))
        g_img->cpy_current_ForSlider(true);   // نرجع للأصل (Slider)
     
    Edge_det=0;
    pixlate=2;
     Pixel_Art=1;   
    Save_Filter = -1;
    Bright    = 0;
    contrast  = 1;
    Satration = 1;
    Blur      = 0;
    Store_last_state_img = false;
}

bool tool_button(const char* label, int id) // Draw & give buttons of toolbar a color when you press on it (green)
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

void tool_icon_button(ToolIcon icon, int id, const char* id_str, const char* tip, ImVec2 size)
{
    if (icon_button(id_str, icon, g_select_tool == id, tip, size, 30.0f))
        g_select_tool = id;      // tool_button update g_selected
}

void draw_toolbar()
{
    ImGuiViewport* vp = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x, vp->WorkPos.y));
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x, TOOLBAR_H));
    //if(theme_flag==true){
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 5.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

//}
   // else{
    //ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 5.0f));
    //ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 1.0f);

    //}
    ImGui::Begin("##Toolbar", nullptr,
        ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar);

    const float B = TOOLBAR_H - 16.0f;           // ارتفاع الزرار بعد الـ padding
    const ImVec2 sq(B, B);                        // زرار مربع
    const ImVec2 wide(B + 20.0f, B);              // زرار الأدوات

    // ---------------- File / Undo / Redo ----------------
if (icon_button("##file", TI_IMAGE_ADD, false, "image menu", sq, 30.0f))
{
    ImGui::OpenPopup("file_menu");
}

if (ImGui::BeginPopup("file_menu"))
{
    if (ImGui::MenuItem("Open Image"))
    {
        open_image();
    }

    ImGui::Separator();

    if (ImGui::MenuItem("Save"))
    {
        // Add function Save here
    }

    if (ImGui::MenuItem("Save as"))
    {
        if (g_img && g_img->current_state && g_img->get_width() > 0 && g_img->get_height() > 0)
        {
            const int w = g_img->get_width();
            const int h = g_img->get_height();
            const int size = w * h * 4; // Assuming 4 channels (RGBA)
            unsigned char* image_data = new unsigned char[size];
            const bool has_paint = (p_img && p_img->current_state &&
                                    p_img->get_width() == w && p_img->get_height() == h);

            if (has_paint) {
                for (int i = 0; i < size; i += 4) {
                    float a_up   = p_img->current_state[i + 3] / 255.0f;
                    float a_down = g_img->current_state[i + 3] / 255.0f;
                    float a_out  = a_up + a_down * (1.0f - a_up);

                    if (a_out > 0.0001f) {
                        image_data[i]     = static_cast<unsigned char>((p_img->current_state[i]     * a_up + g_img->current_state[i]     * a_down * (1.0f - a_up)) / a_out);
                        image_data[i + 1] = static_cast<unsigned char>((p_img->current_state[i + 1] * a_up + g_img->current_state[i + 1] * a_down * (1.0f - a_up)) / a_out);
                        image_data[i + 2] = static_cast<unsigned char>((p_img->current_state[i + 2] * a_up + g_img->current_state[i + 2] * a_down * (1.0f - a_up)) / a_out);
                        image_data[i + 3] = static_cast<unsigned char>(a_out * 255.0f);
                    } else {
                        image_data[i]     = 0;
                        image_data[i + 1] = 0;
                        image_data[i + 2] = 0;
                        image_data[i + 3] = 0;
                    }
                }
            } else {
                std::copy(g_img->current_state, g_img->current_state + size, image_data);
            }

            std::string selected_path = save_file_dialog(0);
            std::cout << "Selected path: " << (selected_path.empty() ? "null" : selected_path) << std::endl;
            if (!selected_path.empty()) {
                save_image_1d(selected_path.c_str(), w, h, 4, image_data);
                g_status = "Saved: " + selected_path;
            }

            delete[] image_data;
        }
    }

    if (ImGui::BeginMenu("Save As")) // اختياري لو عايز تضيف حاجه لو مش عايز احذفها
    {
        if (ImGui::MenuItem("PNG (.png)"))
        {
            // save_as_png();
        }

        if (ImGui::MenuItem("JPG (.jpg)"))
        {
            // save_as_jpg();
        }

        if (ImGui::MenuItem("BMP (.bmp)"))
        {
            // save_as_bmp();
        }

        if (ImGui::MenuItem("TGA (.tga)"))
        {
            // save_as_tga();
        }

        if (ImGui::MenuItem("WEBP (.webp)"))
        {
            // save_as_webp();
        }

        ImGui::EndMenu();
    }

    ImGui::EndPopup();
}


    ImGui::SameLine();

    ImGui::BeginDisabled(!g_img || !g_img->can_undo());
    if (icon_button("##undo", TI_UNDO, false, "Undo", sq, 30.0f) && g_img)
    {
        cancel_filter_preview();
        g_img->undo();
        if (p_img) p_img->undo();                // 3bSabour history Brush
        g_img->to_texture(g_tex);
        if (p_img) p_img->to_texture(p_paint_layer);  // 3bSabour history Brush
        g_img->to_texture(g_mask_tex, 1);
        g_img->cpy_current_ForSlider(false);
        The_Last_Cpy_img = false;
    }
    ImGui::EndDisabled();
    ImGui::SameLine();

    ImGui::BeginDisabled(!g_img || !g_img->can_redo());
    if (icon_button("##redo", TI_REDO, false, "Redo", sq, 30.0f) && g_img)
    {
        cancel_filter_preview();
        g_img->redo();
        if (p_img) p_img->redo();             // 3bSabour history Brush
        if (p_img) p_img->to_texture(p_paint_layer); // 3bSabour history Brush
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex, 1);
        g_img->cpy_current_ForSlider(false);
        The_Last_Cpy_img = false;
    }
    ImGui::EndDisabled();
    ImGui::SameLine();

    // ---------------- الأدوات ----------------
    if (icon_button_pal("##reset", TI_RESET, ui_colors::Danger(), false, "Reset", wide, 30.0f))
    {
        show_warning = true;
    }
    ImGui::SameLine();

    if (icon_button("##crop", TI_CROP, g_select_tool == TOOL_CROP, "Crop", wide, 30.0f))
    {
        select_the_shap = 1;
        g_select_tool = TOOL_CROP;
        if (g_img) g_img->to_texture(g_mask_tex, 1);
    }
    ImGui::SameLine();

    if (icon_button("##select", TI_SELECT, g_select_tool == TOOL_SELECT, "Select", wide, 30.0f))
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

    if (icon_button("##Paint", TI_BRUSH, g_select_tool == TOOL_PAINT, "Paint", wide, 30.0f))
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
        g_select_tool = TOOL_COLOR_MODEL;   // بيعرض قايمة الموديلات بس، النافذة بتفتح لما تختار موديل
    }

    ImGui::SameLine();

    if (icon_button("##save", TI_SAVE, g_select_tool == TOOL_SAVE, "Save", wide, 30.0f))
    {
        int w = g_img->get_width();
        int h = g_img->get_height();
        unsigned char* image_data = nullptr;
        get_saved_image(image_data);


        if (save_path.empty()) {

            std::string selected_path = save_file_dialog(0);
            //std::cout << "Selected path: " << (selected_path.empty() ? "null" : selected_path) << std::endl;
            if (!selected_path.empty()) {
                save_image_1d(selected_path.c_str(), w, h, 4, image_data,jpeg);
                save_path = selected_path; // Update the last save path
            }
            
        }

        else 
        {
            save_image_1d(save_path.c_str(), w, h, 4, image_data);
        }
        
        delete[] image_data;
    }


    ImGui::SameLine();
    if (icon_button("##save_as", TI_SAVE_AS, g_select_tool == TOOL_SAVE, "save as", wide, 30.0f) &&
        g_img && g_img->current_state && g_img->get_width() > 0 && g_img->get_height() > 0)
    {
        save_type =png;
        int w = g_img->get_width();
        int h = g_img->get_height();
        unsigned char* image_data = nullptr;
        get_saved_image(image_data);


        std::string selected_path = save_file_dialog(0);
        //std::cout << "Selected path: " << (selected_path.empty() ? "null" : selected_path) << std::endl;
        if (!selected_path.empty()) {
            save_image_1d(selected_path.c_str(), w, h, 4, image_data);
            save_path = selected_path; // Update the last save path
        }

        delete[] image_data;
    }

       ImGui::SameLine();
if (icon_button("##theme", TI_COLOR_MODEL, false,
                theme_flag ? "Light Mode" : "Dark Mode", wide, 30.0f))
{
    theme_flag = !theme_flag;
    ApplyTheme(theme_flag);
}

    ImGui::End();

    ImGui::PopStyleVar(2);
}

void Draw_Warning_Popup(); // Warning message (تعريفها تحت)

void leave_filters_tool()   // To solve problem of didn't save
{
    if (g_img && Save_Filter != -1)
    {
        g_img->cpy_current_ForSlider(true);   // نرجع للأصل (Slider)
        g_img->to_texture(g_tex);
        Save_Filter = -1;
    }
    The_Last_Cpy_img = false;                 // المرة الجاية نعمل snapshot جديد للأصل
}

void leave_sliders_tool()
{
    if (g_img && slider_preview_pending())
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

// ---------- Layers panel (شمال) ----------
void draw_layers_panel()
{
    ImGuiViewport* vp = ImGui::GetMainViewport();

    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x, vp->WorkPos.y + TOOLBAR_H));
    ImGui::SetNextWindowSize(ImVec2(PANEL_W, vp->WorkSize.y - TOOLBAR_H));

    // ألوان اللوحة دي بس (أسود مايل للرمادي زي VS Code)
    // ImGui::PushStyleColor(ImGuiCol_WindowBg,      ImVec4(0.098f, 0.102f, 0.106f, 1.0f));  // #191A1B الخلفية
    // ImGui::PushStyleColor(ImGuiCol_TitleBg,       ImVec4(0.098f, 0.102f, 0.106f, 1.0f));  // #191A1B العنوان
    // ImGui::PushStyleColor(ImGuiCol_TitleBgActive, ImVec4(0.235f, 0.235f, 0.239f, 1.0f));  // نفس اللون لما تدوس عليها
    // ImGui::PushStyleColor(ImGuiCol_Header,        ImVec4(0.173f, 0.176f, 0.180f, 1.0f));  // #2C2D2E الصف المحدد
    // ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.235f, 0.235f, 0.239f, 1.0f));  // #3C3C3D لما الماوس فوقه
    // ImGui::PushStyleColor(ImGuiCol_HeaderActive,  ImVec4(0.235f, 0.235f, 0.239f, 1.0f));  // #3C3C3D وقت الضغط

    static int prev_tool = -1;
    if (prev_tool != g_select_tool)
    {
        if (prev_tool == TOOL_FILTERS) leave_filters_tool();
        if (prev_tool == TOOL_SLIDERS) leave_sliders_tool();
    }
    prev_tool = g_select_tool;

    ImGui::Begin(Title_Left_window, nullptr, kFixedFlags);
        
    if (g_select_tool == TOOL_FILTERS)
        Draw_Buttoms_of_Filters();

    else if (g_select_tool == TOOL_SLIDERS) Draw_Sliders();

    else if (g_select_tool == TOOL_RESIZE) Draw_Buttoms_of_Resize();

    else if (g_select_tool == TOOL_SELECT) Draw_Buttoms_of_select();

    else if (g_select_tool == TOOL_CROP) Draw_Buttons_Crop();

    else if (g_select_tool == TOOL_PAINT) Draw_paint();

    else if (g_select_tool == TOOL_COLOR_MODEL) Draw_Buttoms_of_Color_Model();

    else strcpy(Title_Left_window, " ");

    ImGui::End();
}

// ---------- Image view (النص) ----------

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
            if (select_the_shap == 1|| select_the_shap == 10||select_the_shap == 81||select_the_shap == 82||select_the_shap == 84||select_the_shap == 85)
                Draw_Rec();

            else if (select_the_shap == 2||select_the_shap == 80||select_the_shap == 83)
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
//   SubBottons




void Draw_Warning_Popup() // Warning message
{
    if (!g_img) return;

    if (!show_warning) return;

    const char* popup_id = "Warning";

    // افتح الـ Modal إذا لم يكن مفتوحاً بعد
    if (!ImGui::IsPopupOpen(popup_id))
    {
        ImGui::OpenPopup(popup_id);
    }

    ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(vp->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(600.0f, 0.0f), ImGuiCond_Appearing);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoMove;

    if (ImGui::BeginPopupModal("Warning", &show_warning, flags))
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
                 p_img->set_selection();             // 3bSabour history Brush
                 g_img->set_selection(); 
                //____Reset_Zoom
                    zoom = 1.0f;
                    offsetX = 0.0f;
                    offsetY = 0.0f;
            //___________________________
                if (p_img) {
                    p_img->remove_changes();             // 3bSabour history Brush
                    p_img->to_texture(p_paint_layer);      // 3bSabour history Brush
                }
                g_img->remove_changes();
                g_img->to_texture(g_mask_tex, 1);   // 3bSabour
                g_img->to_texture(g_tex);
                g_img->cpy_current_ForSlider(false);
                The_Last_Cpy_img = false;
                Store_last_state_img = false;
                Save_Filter = -1;

            }
            show_warning = false;
        }

        ImGui::SameLine();

        if (ImGui::Button("Cancel", ImVec2(140.0f, 50.0f)))
        {
            show_warning = false;
        }
         ImGui::EndPopup();
      
    }
   
       else { 
         show_warning = false;
     }

    
}

// يحول enum الـ UI لقيم cmodel_changer (CMYK مش مدعوم)
int to_cmc_state(cme::ColorModel m)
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
void refresh_cmc_preview()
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
    g_cmc_open = true;      // النافذة بتفتح هنا: أول ما تختار موديل
}

// Save: يحول الصورة الأصلية بنفس cmodel_changer ويكتب النتيجة في الـ undo
static void apply_cmc_to_main(cme::ColorModel m)
{
    const int st = to_cmc_state(m);
    if (!g_img || st < 0) return;

    if (p_img) p_img->store_state();
    g_img->store_state();

    g_img->pix_from_state();          // pix لازم يطابق current_state قبل التحويل
    g_cmc.convert_to_model(g_img, st);
    g_img->state_from_pix();

    // قيم الـ sliders بتاعة الـ channels
    if (CmcHasOffsets()) {
        ApplyCmcOffsets(g_img->current_state, g_img->get_width() * g_img->get_height());
        g_img->pix_from_state();   // نزامن pix مع current_state
    }

    g_img->to_texture(g_tex);
    g_img->to_texture(g_mask_tex, 1);
    g_img->cpy_current_ForSlider(false);
    The_Last_Cpy_img     = false;
    Store_last_state_img = false;

    g_status = std::string("Color model: ") + ColorModelName(m);
}

// نافذة المعاينة (Modal): بتفريز الشاشة اللي وراها لحد Save / Cancel
// Cancel مش محتاج أي undo لأن الأصل ما اتغيرش
void draw_cmc_window()
{
    if (!g_cmc_open) return;

    const char* popup_id = "CMC Preview";
    if (!ImGui::IsPopupOpen(popup_id))
        ImGui::OpenPopup(popup_id);

    ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(vp->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(920.0f, 600.0f), ImGuiCond_Appearing);

    if (ImGui::BeginPopupModal(popup_id, &g_cmc_open, ImGuiWindowFlags_NoCollapse))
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
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(btnW, btnH))) {
            g_cmc_open = false;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    else
    {
        g_cmc_open = false;
    }
}

//_________Welcome Page____________
static bool welcome=false;
static void centered_text(const char* text, ImVec4 color)
{
    float w = ImGui::CalcTextSize(text).x;
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - w) * 0.5f);
    ImGui::TextColored(color, "%s", text);
}
static bool welcomepage()
{
    ImGuiViewport* m = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(m->WorkPos);
    ImGui::SetNextWindowSize(m->WorkSize);

    // الألوان (من درجات VS Code اللي قستها قبل كده)
    const ImVec4 textMain  = ImVec4(0.788f, 0.820f, 0.851f, 1.0f);   // #C9D1D9 نص رئيسي
    const ImVec4 textMuted = ImVec4(0.545f, 0.580f, 0.620f, 1.0f);   // #8B949E نص ثانوي
    const ImU32  accent    = IM_COL32(0, 120, 212, 255);             // #0078D4 الأزرق المميز

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.071f, 0.075f, 0.078f, 1.0f));   // #121314 الخلفية
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

    // NoTitleBar: صفحة كاملة مش محتاجة شريط عنوان
    ImGui::Begin("welcome page", nullptr,
                 kFixedFlags | ImGuiWindowFlags_NoTitleBar );

    // نبدأ من تحت شوية عشان المحتوى كله يتوسّط رأسياً
    // (280 = ارتفاع المحتوى التقريبي، عدّله لو غيّرت الأحجام)
    const float blockH = 280.0f;
    ImGui::SetCursorPosY((ImGui::GetWindowHeight() - blockH) * 0.5f);

    // ---- "Hello!" ----
    ImGui::PushFont(nullptr, 30.0f);
    centered_text("Hello!", textMuted);
    ImGui::PopFont();

    ImGui::Dummy(ImVec2(0, 6));

    // ---- اسم البرنامج (كبير) ----
    ImGui::PushFont(nullptr, 64.0f);
    centered_text("Welcome to Photokoshk", textMain);
    ImGui::PopFont();

    ImGui::Dummy(ImVec2(0, 10));

    // ---- خط قصير بلون مميز تحت العنوان ----
    { // temporary variable 
        ImVec2 p  = ImGui::GetCursorScreenPos();
        float  cx = ImGui::GetWindowPos().x + ImGui::GetWindowWidth() * 0.5f;  // Drawing the colored line.
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImVec2(cx - 40.0f, p.y), ImVec2(cx + 40.0f, p.y + 4.0f), accent, 2.0f);
        ImGui::Dummy(ImVec2(0, 4));
    }

    ImGui::Dummy(ImVec2(0, 14));

    // ---- الجملة الثانوية ----
    ImGui::PushFont(nullptr, 26.0f);
    centered_text("Press down to start!", textMuted);
    ImGui::PopFont();

    ImGui::Dummy(ImVec2(0, 40));

    // ---- الزرار (في النص، بلون مميز وحواف مدورة) ----
    const ImVec2 btn(260.0f, 64.0f); // size of buttom
    ImGui::SetCursorPosX((ImGui::GetWindowWidth() - btn.x) * 0.5f); //Put buttom in the center

    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
    ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.000f, 0.470f, 0.830f, 1.0f));   // #0078D4
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.169f, 0.584f, 0.910f, 1.0f));   // #2B95E8
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.000f, 0.380f, 0.680f, 1.0f));   // أغمق وقت الضغط
    ImGui::PushFont(nullptr, 26.0f);

    if (ImGui::Button("Add photo", btn))
    {
        open_image();
        welcome = (g_img != nullptr && g_img->is_loaded());   // g_img ممكن يبقى nullptr لو المستخدم لغى
    }

    ImGui::PopFont();
    ImGui::PopStyleColor(3);
    ImGui::PopStyleVar();

    ImGui::End();

    ImGui::PopStyleVar();        // WindowBorderSize
    ImGui::PopStyleColor();      // WindowBg
    return true;
}

// ---------- Entry (بتتنادى كل فريم من enviro.cpp) ----------
void draw_ui()
{



     if(!welcome)
    welcomepage() ;

    else 
    {
    static bool ready = false;
    if (!ready) { init_ui(); ready = true; }   // مرة واحدة بس

    draw_toolbar();
    draw_layers_panel();
    draw_image_window();
    draw_cmc_window();
    Draw_Warning_Popup();

    }
}