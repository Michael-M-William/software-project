#include "ui_shapes.h"
#include <cmath>
#include <iostream>

std::vector<point> poly;

// We will use it for selection of Rec & cir
bool Take_Two_pos()
{
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && Num_clecked < 3 && g_image_hovered)
    {
        Num_clecked++;
        ImVec2 mousePos = ImGui::GetMousePos();

        if (Num_clecked == 1)
        {
            sel_x1 = (int)((mousePos.x - origin.x) / g_scale);
            sel_y1 = (int)((mousePos.y - origin.y) / g_scale);
            std::cout << "done pos 1" << std::endl;

            if(g_select_tool==6&&select_the_shap==3)  //if you select paint tool 
            poly.push_back(point(sel_x1, sel_y1));

        }
        else if (Num_clecked == 2)
        {
            sel_x2 = (int)((mousePos.x - origin.x) / g_scale);
            sel_y2 = (int)((mousePos.y - origin.y) / g_scale);
            std::cout << "done pos 2" << std::endl;
            Num_clecked = 0;

             if(g_select_tool==6 && select_the_shap==3 ){ //if you select paint tool 
                poly.push_back(point(sel_x1, sel_y1)); 
                  poly.clear();
             }

            return true;
        }
    }
    return false;
}

bool Take_One_pos()
{
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && g_image_hovered)
    {
        ImVec2 mousePos = ImGui::GetMousePos();

        sel_x1 = (int)((mousePos.x - origin.x) / g_scale);
        sel_y1 = (int)((mousePos.y - origin.y) / g_scale);
        std::cout << "done pos " << Num_clecked << std::endl;
        return true;
    }
    return false;
}

void Draw_Rec() // We will use it in Draw_image_window for Select_the_shapion_Rec
{
    ImDrawList* dl = ImGui::GetWindowDrawList();

    int r = 0,g = 255,b = 0,a = 255; //Green    

    if(select_the_shap==10)
    {
        r = 255;g = 0;b = 0;a = 255; //Red  
    }
    else if(select_the_shap==84||select_the_shap==85)
    {
        r = 0;g = 0;b = 255;a = 255; //Blue  
    }

    

    if (Num_clecked == 1)
    {
        ImVec2 p1(origin.x + sel_x1 * g_scale, origin.y + sel_y1 * g_scale);//  اداثيات النقطة الاولى الثابته
        ImVec2 p2 = ImGui::GetMousePos();
        dl->AddRect(p1, p2, IM_COL32(r,g,b,a), 0.0f, 0, 2.0f);
    }
    else if (Num_clecked == 2)
    {
        ImVec2 p1(origin.x + sel_x1 * g_scale, origin.y + sel_y1 * g_scale);
        ImVec2 p2(origin.x + sel_x2 * g_scale, origin.y + sel_y2 * g_scale);
        dl->AddRect(p1, p2,IM_COL32(r,g,b,a) , 0.0f, 0, 2.0f);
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
        if(select_the_shap==83)dl->AddCircle(center, radius, IM_COL32(0,0, 255, 255), 0, 2.0f);
        else{dl->AddCircle(center, radius, IM_COL32(0, 255, 0, 255), 0, 2.0f);}
    }
    else if (Num_clecked == 2)
    {
        ImVec2 center(origin.x + sel_x1 * g_scale, origin.y + sel_y1 * g_scale); // المركز الثابت
        ImVec2 p2(origin.x + sel_x2 * g_scale, origin.y + sel_y2 * g_scale);     // النقطة المثبتة

        int radius = std::hypot(p2.x - center.x, p2.y - center.y);
        dl->AddCircle(center, radius, IM_COL32(0, 255, 0, 255), 0, 2.0f);
    }
}

// We will use it for polygon
void Draw_Polygon()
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