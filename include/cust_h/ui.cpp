#include "ui.h"
#include "imgui.h"
#include "file_dialog.h"
#include "texture.h"
#include "image.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstdint>
#include <string>
#include <cstring>
#include <iostream>

// ---------- Globals ----------
static image*      g_img = nullptr;               // الصورة المفتوحة حالياً (البكسلات + المسار)
static Texture     g_tex;                         // نسختها على كارت الشاشة عشان تظهر
static std::string g_status = "No image loaded";  // رسالة الحالة
static const float PANEL_W = 400.0f;              // عرض لوحة الطبقات
static const float TOOLBAR_H = 70.0f;
            // عرض لوحة الطبقات

static const ImGuiWindowFlags kFixedFlags = // تحملخصائص البرنامج 
    ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse;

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
/**************Intlization of toolbar******************/


static int g_selected_tool = -1;  //Which tool is selected by index.
enum ToolId {
    //  Determine which buttom is pressed.
    TOOL_SELECT, TOOL_MOVE, TOOL_CROP, TOOL_BRUSH,
    TOOL_ARROW,  TOOL_TEXT, TOOL_ERASER, TOOL_FILTERS,TOOL_RESIZE
};

static bool tool_button(const char* label, int id) // Draw & give buttons of toolbar a color when you press on it (green)
{
    bool selected = (g_selected_tool == id);

    if (selected)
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
    if (selected)
    {
        ImVec2 min = ImGui::GetItemRectMin();
        ImVec2 max = ImGui::GetItemRectMax();
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImVec2(min.x, max.y - 3.0f),
            ImVec2(max.x, max.y),
            IM_COL32(110, 210, 35, 255));
    }

    if (clicked) g_selected_tool = id;     // الأداة دي بقت هي المختارة
    return clicked;
}

static void Draw_Test(); // test will be deleted 
static bool Draw_Buttoms_of_Filters();// test will be deleted 
static char Title_Left_window[20]=" ";// test will be deleted 

static void draw_toolbar()  //Draw toolbar like undo, redo, filters etc
{
    ImGuiViewport* vp = ImGui::GetMainViewport();

    // الشريط تحت الـ Main Menu Bar
    ImGui::SetNextWindowPos(ImVec2(vp->WorkPos.x, vp->WorkPos.y));
    ImGui::SetNextWindowSize(ImVec2(vp->WorkSize.x, TOOLBAR_H));

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 5.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.11f, 0.11f, 0.11f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Border,   ImVec4(0.20f, 0.20f, 0.20f, 1.0f));

    ImGui::Begin(
        "##Toolbar",
        nullptr,
        ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoScrollbar
    );

    // ---------------- File / Undo / Redo ----------------
    if (ImGui::Button("File", ImVec2(TOOLBAR_H, TOOLBAR_H)))
    {
        open_image();
    }
    ImGui::SameLine();


    if (ImGui::Button("Undo",ImVec2(TOOLBAR_H,TOOLBAR_H)))
    {
         g_img->undo();
        g_img->to_texture(g_tex);
    }
    ImGui::SameLine();

    if (ImGui::Button("Redo",ImVec2(TOOLBAR_H,TOOLBAR_H)))
    {
        g_img->redo();
        g_img->to_texture(g_tex);
    }
    ImGui::SameLine();

    ImGui::Dummy(ImVec2(10, 0));
    ImGui::SameLine();

    // ---------------- الأدوات (كل واحدة ورا التانية) ----------------
    if (tool_button("Select", TOOL_SELECT))
    {
        // >>> حط فانكشن الـ Select هنا
    }
    ImGui::SameLine();

    if (tool_button("Move", TOOL_MOVE))
    {
        
    }
    ImGui::SameLine();

    if (tool_button("Crop", TOOL_CROP))
    {
        // >>> حط فانكشن الـ Crop هنا
    }
    ImGui::SameLine();

    if (tool_button("Brush", TOOL_BRUSH))
    {
        // >>> حط فانكشن الـ Brush هنا
    }
    ImGui::SameLine();

    if (tool_button("Arrow", TOOL_ARROW))
    {              
        // g_status = "ARROW IS WORKING!"; // الجملة دي هتظهر جوه البرنامج نفسه
        std::cout<<"It is work"<<std::endl;
    }
    ImGui::SameLine();

    if (tool_button("Text", TOOL_TEXT))
    {
        // >>> حط فانكشن الـ Text هنا
    }
    ImGui::SameLine();

    if (tool_button("Eraser", TOOL_ERASER))
    {

    }
    ImGui::SameLine();

    if (tool_button("Filters", TOOL_FILTERS))
    {
          strcpy(Title_Left_window,"  Filter types") ;
    
    }
     ImGui::SameLine();

     if (tool_button("Resize", TOOL_RESIZE))
    {     
        strcpy(Title_Left_window,"Resizing");
                   
    }
    ImGui::SameLine();
    

    ImGui::End();

    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(2);
}

 

   static bool Draw_Buttoms_of_Resize();
// ---------- Layers panel (شمال) ----------
static ImVec2 origin; 
   static int Num_clecked=0; 
   static int x1,x2,y1,y2;
   static float  g_scale = 1.0f; // لحفظ نسبة تصغير/تكبير الصورة
   static bool   g_image_hovered = false; // للتأكد إن الدوسة جوه الصورة مش على الزراير

static void draw_layers_panel()
{        

    ImGuiViewport* vp = ImGui::GetMainViewport();

ImGui::SetNextWindowPos(
    ImVec2(
        vp->WorkPos.x,
        vp->WorkPos.y + TOOLBAR_H+5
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

    ImGui::Begin(Title_Left_window, nullptr, kFixedFlags);

    // ... باقي الكود زي ما هو (الـ Selectable بتاع الطبقات) ...

          if(g_selected_tool==7)
            Draw_Buttoms_of_Filters();

             else if(g_selected_tool==TOOL_RESIZE)
                       Draw_Buttoms_of_Resize();
        else if(g_selected_tool==TOOL_ARROW)
        {           
               ImGui::Dummy(ImVec2(0, 15));

             if(ImGui::Button("Cancel Selection",ImVec2(300,50)))
             {       
                  g_img->set_selection();
                  g_img->to_texture(g_tex);
                  Num_clecked=0;
             }

            else if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&Num_clecked<3&& g_image_hovered)
            {   Num_clecked++;
            ImVec2 mousePos = ImGui::GetMousePos();

            if(Num_clecked==1)
            {
                    x1 = (int)((mousePos.x - origin.x) / g_scale);
                    y1 = (int)((mousePos.y - origin.y) / g_scale);
              std::cout<<"done pos 1"<<std::endl;
            }
             else if(Num_clecked==2)
             {
              x2 = (int)((mousePos.x - origin.x) / g_scale);
                    y2 = (int)((mousePos.y - origin.y) / g_scale);
              std::cout<<"done pos 2"<<std::endl;

              g_img->rec_selection(x1,y1,x2,y2);

             }
            

             else Num_clecked=0;

                
                        

            }
             
        }
            else strcpy(Title_Left_window," ");

    ImGui::End();

    ImGui::PopStyleColor(6);     // لازم الرقم = عدد الـ Push (6)
}

// ---------- Image view (النص) ----------
 

 void Draw_Rec() // We will use in Draw_image_window for Selection_Rec
 {
 ImDrawList* dl = ImGui::GetWindowDrawList();

            if (Num_clecked == 1)
            {
                ImVec2 p1(origin.x + x1 * g_scale, origin.y + y1 * g_scale);//  اداثيات النقطة الاولى الثابته
                ImVec2 p2 = ImGui::GetMousePos();
                dl->AddRect(p1, p2, IM_COL32(0, 255, 0, 255), 0.0f, 0, 2.0f);
            }
       
            else if (Num_clecked == 2)
            {
                ImVec2 p1(origin.x + x1 * g_scale, origin.y + y1 * g_scale);
                ImVec2 p2(origin.x + x2 * g_scale, origin.y + y2 * g_scale);
                dl->AddRect(p1, p2, IM_COL32(0, 255, 0, 255), 0.0f, 0, 2.0f);
            }

 }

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

       origin = ImGui::GetItemRectMin();  //! 
       g_scale = scale;
       g_image_hovered = ImGui::IsItemHovered(); //  اتأكد اني جو حدود الصورة

if (g_selected_tool == TOOL_ARROW)   // رسم مستطيل مع الصورة 
        {
           Draw_Rec();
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

// ---------- Entry (بتتنادى كل فريم من enviro.cpp) ----------
void draw_ui()
{   
    float size=50.0f;
    static bool ready = false;
    if (!ready) { init_ui(); ready = true; }   // مرة واحدة بس

    // draw_menu_bar();
     draw_toolbar();
    draw_layers_panel();
    draw_image_window();





//    Draw_Test();
   
}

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
 int zoom = 0;
static bool Draw_Buttoms_of_Filters()
{               
     ImGui::Dummy(ImVec2(0, 15));// Vertical space 

    if(ImGui::Button("Grayscale",ImVec2(150,50)))
     {            
            g_img->Grayscale();
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));
     if(ImGui::Button("Inversion",ImVec2(150,50)))
     { 
            g_img->Color_inversion();
        g_img->to_texture(g_tex);

     }
    ImGui::Dummy(ImVec2(0, 15));// Vertical space

    if(ImGui::Button("Sepia",ImVec2(150,50)))
     {
            g_img->sepia();
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));// Vertical space

     if(ImGui::Button("threshold",ImVec2(150,50)))
     {
            g_img->threshold();
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));// Vertical space


if(ImGui::SliderInt("Brightness",&zoom,-100,100))
{
      g_img->Return_To_Oreginal_img();
   g_img->Brightness(zoom);
   g_img->to_texture(g_tex);

}
  
    //  ImGui::Dummy(ImVec2(0, 15));// Vertical space

    //  if(ImGui::Button("contrast",ImVec2(150,50)))  //What is This ? 
    //  {
    //         g_img->contrast();
    //     g_img->to_texture(g_tex);

    //  }
          return true;

}

static bool Draw_Buttoms_of_Resize()
{               
     ImGui::Dummy(ImVec2(0, 15));// Vertical space 

    if(ImGui::Button("V mirror",ImVec2(150,50)))
     {            
            g_img->V_Mirror_gui();
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));
     if(ImGui::Button("H mirror",ImVec2(150,50)))
     { 
            g_img->H_Mirror_gui();
        g_img->to_texture(g_tex);

     }

     ImGui::Dummy(ImVec2(0, 15));// Vertical space

     if(ImGui::Button("Rotate 90 cw",ImVec2(150,50)))
     {
            g_img->rotate_90_clockwise();
            // g_img->swapp();

        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));// Vertical space


 if(ImGui::Button("Rotate 90 ccw",ImVec2(150,50)))
     {
            g_img->rotate_90_ccw();
        g_img->to_texture(g_tex);

     }
    //  ImGui::Dummy(ImVec2(0, 15));// Vertical space
  
    //  ImGui::Dummy(ImVec2(0, 15));// Vertical space

    //  if(ImGui::Button("contrast",ImVec2(150,50)))  //What is This ? 
    //  {
    //         g_img->contrast();
    //     g_img->to_texture(g_tex);

    //  }
          return true;

}