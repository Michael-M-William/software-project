#include "ui.h"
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

// ---------- Globals ----------
static image*      g_img = nullptr;               // الصورة المفتوحة حالياً (البكسلات + المسار)
static Texture     g_tex;                         // نسختها على كارت الشاشة عشان تظهر
static std::string g_status = "No image loaded";  // رسالة الحالة
static const float PANEL_W = 400.0f;              // عرض لوحة الطبقات
static const float TOOLBAR_H = 70.0f;

static Texture g_mask_tex;      // 3bSabour 
static Texture g_paint_layer;  // michael    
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
    //image* overlay = new image
    
                                   // 2) الكلاس يقرأ الملف ويطلّع البكسلات
    if (!fresh->is_loaded()) {                                           //    فشل؟ نسيب الصورة القديمة زي ما هي
        delete fresh;
        g_status = "Failed to load: " + path;
        return;
    }

    delete g_img;                                                         // 3) امسح الصورة القديمة
    g_img = fresh;
    g_img->to_texture(g_tex);  // Abo Tarek
    g_img->to_texture(g_mask_tex,1);  //3bSabour  , the base for selection mask 
    g_img->to_texture(g_paint_layer,0);     //michael                                   // 4) ارفعها للكارت (الـ texture بس)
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

static int g_select_tool = -1;  //Which tool is select_the_shaped by index.
enum ToolId {
    //  Determine which buttom is pressed.
    TOOL_RESET, TOOL_CROP,
    TOOL_SELECT, TOOL_FILTERS,TOOL_RESIZE,TOOL_SLIDERS
};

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
 static int select_the_shap=-1;//For Selection
static void Draw_Test(); // test will be deleted 
static bool Draw_Buttoms_of_Filters();// test will be deleted 
static char Title_Left_window[20]=" ";// test will be deleted 
static bool w=false;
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
        g_img->to_texture(g_mask_tex,1);
        g_img->cpy_current_ForSlider(false);
        
    }
    ImGui::SameLine();

    if (ImGui::Button("Redo",ImVec2(TOOLBAR_H,TOOLBAR_H)))
    {
        g_img->redo();
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex,1);
        g_img->cpy_current_ForSlider(false);
        // w=false;
    }
    ImGui::SameLine();

    ImGui::Dummy(ImVec2(10, 0));
    ImGui::SameLine();

    // ---------------- الأدوات (كل واحدة ورا التانية) ----------------
    if (tool_button("Reset", TOOL_RESET))
    {
        g_img->remove_changes();
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex,1);
    }
    ImGui::SameLine();

    if (tool_button("Crop", TOOL_CROP))
    {
         select_the_shap=1;
    }
    ImGui::SameLine();

    if (tool_button("Select", TOOL_SELECT))
    {              
        // g_status = "ARROW IS WORKING!"; // الجملة دي هتظهر جوه البرنامج نفسه
        strcpy(Title_Left_window,"Select_the_shapion");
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

     if (tool_button("Sliders",TOOL_SLIDERS ))
    {     
        strcpy(Title_Left_window,"Sliders");
        w=false;
       
    
    }
    ImGui::End();

    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(2);
}

 
      static bool Draw_Buttoms_of_select();
   static bool Draw_Buttoms_of_Resize();
   static bool Draw_Buttons_Crop();
   static bool Draw_Sliders();
// ---------- Layers panel (شمال) ----------
static ImVec2 origin; 

   static int Num_clecked=0; 
   static int sel_x1=0,sel_x2=0,sel_y1=0,sel_y2=0;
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

    // ... باقي الكود زي ما هو (الـ Select_the_shapable بتاع الطبقات) ...

          if(g_select_tool==TOOL_FILTERS)     Draw_Buttoms_of_Filters();

        else if(g_select_tool==TOOL_SLIDERS) Draw_Sliders();

          else if(g_select_tool==TOOL_RESIZE) Draw_Buttoms_of_Resize();

          else if(g_select_tool==TOOL_SELECT) Draw_Buttoms_of_select();

          else if(g_select_tool==TOOL_CROP) Draw_Buttons_Crop();

        // else if(g_select_tool==TOOL_SELECT)
        // {           
        //        ImGui::Dummy(ImVec2(0, 15));

        //      if(ImGui::Button("Cancel Select_the_shapion",ImVec2(300,50)))
        //      {       
        //           g_img->set_select_the_shapion();
        //           g_img->to_texture(g_tex);
        //           Num_clecked=0;
        //      }

        //     else if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)&&Num_clecked<3&& g_image_hovered)
        //     {   Num_clecked++;
        //     ImVec2 mousePos = ImGui::GetMousePos();

        //     if(Num_clecked==1)
        //     {
        //             sel_x1 = (int)((mousePos.x - origin.x) / g_scale);
        //             sel_y1 = (int)((mousePos.y - origin.y) / g_scale);
        //       std::cout<<"done pos 1"<<std::endl;
        //     }
        //      else if(Num_clecked==2)
        //      {
        //       sel_x2 = (int)((mousePos.x - origin.x) / g_scale);
        //             sel_y2= (int)((mousePos.y - origin.y) / g_scale);
        //       std::cout<<"done pos 2"<<std::endl;

        //       g_img->rec_select_the_shapion(sel_x1=0,sel_y1,sel_x2,sel_y2=0);

        //      }
            

        //      else Num_clecked=0;

                
                        

        //     }
             
        // }
            else strcpy(Title_Left_window," ");

    ImGui::End();

    ImGui::PopStyleColor(6);     // لازم الرقم = عدد الـ Push (6)
}

// ---------- Image view (النص) ----------
 

 void Draw_Rec() // We will use it in Draw_image_window for Select_the_shapion_Rec
 {
 ImDrawList* dl = ImGui::GetWindowDrawList();

            if (Num_clecked == 1)
            {
                ImVec2 p1(origin.x + sel_x1 * g_scale, origin.y + sel_y1 * g_scale);//  اداثيات النقطة الاولى الثابته
                ImVec2 p2 = ImGui::GetMousePos();
                dl->AddRect(p1, p2, IM_COL32(0, 255, 0, 255), 0.0f, 0, 2.0f);
            }
       
            else if (Num_clecked == 2)
            {
                ImVec2 p1(origin.x + sel_x1 * g_scale, origin.y + sel_y1 * g_scale);
                ImVec2 p2(origin.x + sel_x2 * g_scale, origin.y + sel_y2* g_scale);
                dl->AddRect(p1, p2, IM_COL32(0, 255, 0, 255), 0.0f, 0, 2.0f);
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
                (ImTextureID)(intptr_t)g_paint_layer.id,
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

if (g_select_tool == TOOL_SELECT||g_select_tool==TOOL_CROP)   // رسم مستطيل مع الصورة 
        {        
            if(select_the_shap==1)Draw_Rec();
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
 int Bright = 0;
 float contrast = 1.5;
 float Satration = 1.5;
 float Blur = 0;
  int Save_Filter=-1;
 static bool ApplyFilter=false;
static bool Draw_Buttoms_of_Filters()
{                 
     ImGui::Dummy(ImVec2(0, 15));// Vertical space 

    if(ImGui::Button("Save Filter",ImVec2(150,50)))
     {              
        ApplyFilter=true; 
//         switch (Save_Filter)
// {
//     case 0:   
//        g_img->store_state();
       
//         break;

//     case 1:
//         g_img->apply_filter(&image::Color_inversion);
      
//         break;

//     case 2:
//              g_img->apply_filter(&image::sepia);
     
//         break;

//     case 3:
//            g_img->apply_filter(&image::threshold);
      
//         break;

//     case 4:
//              g_img->apply_filter(&image::Sharpen);
      
//         break;

//     case 5:
//         g_img->apply_filter(&image::color_channel_isolation,0);
       
//         break;

//     case 6:
//         g_img->apply_filter(&image::color_channel_isolation,1);
       
//         break;

//     case 7:
//          g_img->apply_filter(&image::color_channel_isolation,2);
       
//         break;

//     default:
//         // لو القيمة بره 0..7
//         break;
// }          
          g_img->store_state();

     }

     ImGui::Dummy(ImVec2(0, 15));// Vertical space 

    if(ImGui::Button("Grayscale",ImVec2(150,50)))
     {           Save_Filter=0;
        g_img->apply_filter(&image::Grayscale);
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));
     if(ImGui::Button("Inversion",ImVec2(150,50)))
     { Save_Filter=1;
          g_img->apply_filter(&image::Color_inversion);
        g_img->to_texture(g_tex);

     }
    ImGui::Dummy(ImVec2(0, 15));// Vertical space

    if(ImGui::Button("Sepia",ImVec2(150,50)))
     {  Save_Filter=2;
           g_img->apply_filter(&image::sepia);
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));// Vertical space

     if(ImGui::Button("threshold",ImVec2(150,50)))
     {       Save_Filter=3;
            g_img->apply_filter(&image::threshold);
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));// Vertical space

    //  if(ImGui::Button("Sharpen",ImVec2(150,50)))
    //  {    Save_Filter=4;
    //        g_img->apply_filter(&image::Sharpen,);
    //     g_img->to_texture(g_tex);

    //  }
    //  ImGui::Dummy(ImVec2(0, 15));// Vertical space


     if(ImGui::Button("R_color_Iso",ImVec2(150,50)))
     {     Save_Filter=5;
         g_img->apply_filter(&image::color_channel_isolation,0);
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));// Vertical space
     if(ImGui::Button("G_color_Iso",ImVec2(150,50)))
     {     
       Save_Filter=6;
         g_img->apply_filter(&image::color_channel_isolation,1);
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));// Vertical space
     if(ImGui::Button("B_color_Iso",ImVec2(150,50)))
     {     Save_Filter=7;
         g_img->apply_filter(&image::color_channel_isolation,2);
        g_img->to_texture(g_tex);

     }
     ImGui::Dummy(ImVec2(0, 15));// Vertical space


if(ImGui::SliderInt("Brightness",&Bright,-255,255))
{
    //    g_img->Return_To_Oreginal_img();
     g_img->apply_filter_without_saving(&image::Brightness,Bright);
   g_img->to_texture(g_tex);

}
     ImGui::Dummy(ImVec2(0, 15));// Vertical space


if(ImGui::SliderFloat2("contrast",&contrast,0.0,3.0))
{
      g_img->Return_To_Oreginal_img();
   g_img->Brightness(Bright);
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
        g_img->update_texture(g_tex);
        g_img->update_texture(g_mask_tex,1);

     }
     ImGui::Dummy(ImVec2(0, 15));
     if(ImGui::Button("H mirror",ImVec2(150,50)))
     { 
        g_img->H_Mirror_gui();
        g_img->update_texture(g_tex);
        g_img->update_texture(g_mask_tex,1);

     }

     ImGui::Dummy(ImVec2(0, 15));// Vertical space

     if(ImGui::Button("Rotate 90 cw",ImVec2(200,50)))
     {
            g_img->Rotate(1);
            // g_img->swapp();

        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex,1);

     }
     ImGui::Dummy(ImVec2(0, 15));// Vertical space


 if(ImGui::Button("Rotate 90 ccw",ImVec2(200,50)))
     {
          g_img->Rotate(0);
        g_img->to_texture(g_tex);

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
              return true; 
             }
            }
            return false;  

   }   

   int tolerance=25;
static bool Draw_Buttoms_of_select()
{               
     ImGui::Dummy(ImVec2(0, 15));// Vertical space 

    if(ImGui::Button("Rectangle",ImVec2(150,50))||select_the_shap==1)
     {               
         select_the_shap=1;
          if(Take_Two_pos()) 
         {
            g_img->rec_selection(sel_x1,sel_y1,sel_x2,sel_y2);
         }
    }
    
    ImGui::Dummy(ImVec2(0, 15));

     if(ImGui::Button("Circle",ImVec2(150,50))||select_the_shap==2)
     {     
         select_the_shap=2;
                     
         if(Take_Two_pos()) 
         {
            g_img->circle_selection(sel_x1,sel_y1,sel_x2,sel_y2);
         }


     }
      ImGui::Dummy(ImVec2(0, 15));

     if(ImGui::Button("Polygon",ImVec2(150,50))||select_the_shap==3)
     {     
         select_the_shap=3;
          if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)&& g_image_hovered)
    {                Num_clecked++;
                ImVec2 mousePos = ImGui::GetMousePos();
            
                    sel_x1 = (int)((mousePos.x - origin.x) / g_scale);
                    sel_y1 = (int)((mousePos.y - origin.y) / g_scale);
              std::cout<<"done pos "<<Num_clecked<<std::endl;
              poly.push_back(point(sel_x1, sel_y1));
             g_img->add_point(sel_x1,sel_y1);

    }    
    if(applay_polygon)
    {
        g_img->polygon_selection();
        applay_polygon=false;
        g_img->update_texture(g_mask_tex,1);             // 3bSabour
    }
     
    
}
         
        ImGui::SameLine();

            if(ImGui::Button("Apply",ImVec2(100,50)))
             {       
                    applay_polygon=true;
                    poly.clear();       // يوقف رسم الخطوط والخط اللايف مع الماوس فوراً
                    Num_clecked = 0;    // يرجع العداد للصفر عشان تبدأ شكل جديد براحتك
             }



      ImGui::Dummy(ImVec2(0, 15));
           

     if(ImGui::Button("Cancel Selection",ImVec2(300,50)))
             {       
                  g_img->set_selection();
                 // g_img->to_texture(g_tex);                   // 3bSabour
                  g_img->to_texture(g_mask_tex,1);              // 3bSabour
                  Num_clecked=0;
             }
                ImGui::Dummy(ImVec2(0, 15));
           
     if(ImGui::Button("Show only selected",ImVec2(300,50)))
             {       
                 if(g_img->selection_is_applied())              //3bSabour
                 {
                    g_img->show_selection();
                    g_img->to_texture(g_mask_tex,1);           //3bSabour
                 }
                 // g_img->update_texture(g_tex);
             }

              ImGui::Dummy(ImVec2(0, 15));
           
     if(ImGui::Button("Reverse Selection",ImVec2(300,50)))
             {       
                  g_img->reverse_selection();                  //3bSabour
                  g_img->to_texture(g_mask_tex,1);
             } 

             ImGui::Dummy(ImVec2(0, 15));
           
     if(ImGui::Button("Hide Selection",ImVec2(300,50)))
             {       
                  g_img->hide_selection();                  //3bSabour
                  g_img->to_texture(g_mask_tex,1);
             } 

             if(ImGui::Button("Remove not Selected",ImVec2(300,50)))
             {       
                  g_img->remove_not_selected();                  //3bSabour
                  g_img->update_texture(g_tex);
               //   g_img->to_texture(g_mask_tex,1);
             } 

            

            // ImGui::Dummy(ImVec2(0, 15));
            ImGui::Dummy(ImVec2(0, 15)); 

                   if(ImGui::IsMouseClicked(ImGuiMouseButton_Left)&& g_image_hovered)
            {   Num_clecked++;
                 ImVec2 mousePos = ImGui::GetMousePos();

           
                    sel_x1 = (int)((mousePos.x - origin.x) / g_scale);
                    sel_y1 = (int)((mousePos.y - origin.y) / g_scale);
              std::cout<<"done pos 1"<<std::endl;
            //   g_img->narrow_magic_wand(sel_x1,sel_y1,tolerance);
            
                   
             

            }  
            ImGui::Dummy(ImVec2(0, 15));


                  if(ImGui::SliderInt("Tolerance",&tolerance,3,100))
              {
                        

              }  


               if(ImGui::Button("Narrow Magic wand",ImVec2(300,50)))
             {  
                    
              
                  g_img->narrow_magic_wand(sel_x1,sel_y1,tolerance);
                  g_img->to_texture(g_tex);
                  g_img->update_texture(g_mask_tex,1);
      


            } 

                if(ImGui::Button("Broad Magic wand",ImVec2(300,50)))
             {  
                    
              
                  g_img->broad_magic_wand(sel_x1,sel_y1,tolerance);
                  g_img->to_texture(g_tex);
                  g_img->update_texture(g_mask_tex,1);
      


            } 



          return true;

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


static bool t=false;
static bool s=false;
static  float finalVal=-1;
bool Active[2]={false};
 int indexToSlid=-1;
static bool Draw_Sliders()
{                
     
    if(!w){g_img->cpy_current_ForSlider(false);w=true;}

     ImGui::Dummy(ImVec2(0, 15));
           
     if(ImGui::Button("Save",ImVec2(150,50)))
    {       
            
                g_img->cpy_current_ForSlider(true); // Current=Slider

switch (indexToSlid)
{
    case 0:
        g_img->apply_filter(&image::Brightness,finalVal);
        break;

    case 1:
       g_img->apply_filter(&image::contrast,finalVal);
        break;

    case 2:
        g_img->apply_filter(&image::saturation,finalVal);
        break;

    case 3:
       g_img->apply_filter(&image::Blur,finalVal);
        break;

    case 4:
        // الحالة 4
        break;

    case 5:
        // الحالة 5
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
           contrast=1.5;
           contrast=1.5;
         g_img->to_texture(g_tex); 
        //  w=false;   
         g_img->cpy_current_ForSlider(false); //Slider=current

    }  
      
    
    ImGui::Dummy(ImVec2(0, 15));

   if(ImGui::SliderInt("Brightness",&Bright,-255,255))
{                indexToSlid=0;
               
    finalVal=Bright;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::Brightness,Bright);
   g_img->to_texture(g_tex);  

}      

    ImGui::Dummy(ImVec2(0, 15));
    
   if(ImGui::SliderFloat("contrast",&contrast,0.0,3.0))
{                 
                 indexToSlid=1;
    finalVal=contrast;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::contrast,contrast);
   g_img->to_texture(g_tex);

}       
   ImGui::Dummy(ImVec2(0, 15));
    
   if(ImGui::SliderFloat("saturation",&Satration,0.0,3.0))
{                 
                 indexToSlid=2;
    finalVal=Satration;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::saturation,Satration);
   g_img->to_texture(g_tex);

}      
   ImGui::Dummy(ImVec2(0, 15));

    
   if(ImGui::SliderFloat("Blur",&Blur,1,25))
{                 
                 indexToSlid=3;
    finalVal=Satration;
          g_img->cpy_current_ForSlider(true);
   g_img->apply_filter_without_saving(&image::Blur,Blur);
   g_img->to_texture(g_tex);

}  
  
   
          return true;

}
  
static bool Draw_Buttons_Crop()
{               
        
    
     ImGui::Dummy(ImVec2(0, 15));
     if(ImGui::Button("Crop_Rect",ImVec2(150,50))||select_the_shap==1)
     {  select_the_shap=1;
        if(Take_Two_pos())
        {
            g_img->Crop(sel_x1,sel_y1,sel_x2,sel_y2);
            g_img->to_texture(g_tex);
        }

     }

  
          return true;

}
  

