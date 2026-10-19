#include "ui.h"
#include "imgui.h"
#include "file_dialog.h"
#include "texture.h"
#include "image.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstdint>
#include <string>
#include <iostream>

// ---------- Globals ----------
static image*      g_img = nullptr;               // الصورة المفتوحة حالياً (البكسلات + المسار)
static Texture     g_tex;                         // نسختها على كارت الشاشة عشان تظهر
static std::string g_status = "No image loaded";  // رسالة الحالة
static const float PANEL_W = 350.0f;              // عرض لوحة الطبقات

static const ImGuiWindowFlags kFixedFlags = // تحملخصائص البرنامج 
    ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;

// ---------- Initialization ----------
static void init_ui()
{
    ImGuiStyle& style = ImGui::GetStyle();
    ImGuiIO& io = ImGui::GetIO();

    io.FontGlobalScale = 1.7f;  //  مسئول عن تكبير الخط بتاع البرنامج 
    ImGui::StyleColorsLight();   //  (light theme)

    style.Colors[ImGuiCol_WindowBg]  = ImVec4(1, 1, 1, 1); //R,G,B,A & The colors of windows
    style.Colors[ImGuiCol_ChildBg]   = ImVec4(1, 1, 1, 1); //  The colors of child windows
    style.Colors[ImGuiCol_PopupBg]   = ImVec4(1, 1, 1, 1); //The colors of Popups like open,file etc.
    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(1, 1, 1, 1); //
    style.Colors[ImGuiCol_Text]      = ImVec4(0, 0, 0, 1); //The color of fonts (Black).
}

// ---------- Actions ----------
static void open_image()
{
    std::string path = open_file_dialog();                                // 1) المستخدم يختار الملف
    if (path.empty()) { std::cout << "error in path" << std::endl; return; }   // المستخدم لغى

    image* fresh = new image (path.c_str());
    
                                   // 2) الكلاس يقرأ الملف ويطلّع البكسلات
    if (!fresh->is_loaded()) {                                           //    فشل؟ نسيب الصورة القديمة زي ما هي
        delete fresh;
        g_status = "Failed to load: " + path;
        return;
    }

    delete g_img;                                                         // 3) امسح الصورة القديمة
    g_img = fresh;
    g_img->to_texture(g_tex);                                             // 4) ارفعها للكارت (الـ texture بس)
    g_status = path;
}

// ---------- Menu bar ----------
static void draw_menu_bar()
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("Open", "Ctrl+O")) open_image();
            if (ImGui::MenuItem("Save", "Ctrl+S")) { /* لسه */ }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit"))
                glfwSetWindowShouldClose(glfwGetCurrentContext(), true);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Edit"))
        {
            ImGui::MenuItem("No thing yet");
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("View"))
        {
            ImGui::MenuItem("No thing yet");
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Tools"))
        {
            ImGui::MenuItem("Crop");
            ImGui::MenuItem("Brush");
            ImGui::MenuItem("Eraser");
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help"))
        {
            ImGui::MenuItem("About");
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }

    // اختصار Ctrl+O
    if (ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_O, false))
        open_image();
}

// ---------- Layers panel (شمال) ----------
static void draw_layers_panel()
{
    ImGuiViewport* vp = ImGui::GetMainViewport(); //   بتجيب الاحداثيات بتاعت المساحة المتاحه للعمل 
    ImGui::SetNextWindowPos(vp->WorkPos);          // تحت شريط القوائم مباشرة
    ImGui::SetNextWindowSize(ImVec2(PANEL_W, vp->WorkSize.y)); //350 p from the window 

    ImGui::Begin("Layers", nullptr, kFixedFlags);// nullptr-> مفيش ور اغلاق النافذة

    static int selected = 0;
    const char* layers[] = { "Background", "Image", "Text Layer" };
    for (int i = 0; i < 3; i++)
        if (ImGui::Selectable(layers[i], selected == i))
            selected = i;

    ImGui::End();
}

// ---------- Image view (النص) ----------
static void draw_image_window()
{
    ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x + PANEL_W, vp->WorkPos.y));
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x - PANEL_W, vp->WorkSize.y));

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

// ---------- Entry (بتتنادى كل فريم من enviro.cpp) ----------
void draw_ui()
{
    static bool ready = false;
    if (!ready) { init_ui(); ready = true; }   // مرة واحدة بس

    draw_menu_bar();
    draw_layers_panel();
    draw_image_window();
}