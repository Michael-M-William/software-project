#include "ui_buttons.h"
#include "ui_shapes.h"
#include "toolbar_icons.h"
#include "imgui.h"
#include "image.h"
#include "brush.h"
#include <string>
#include <ui_state.h>





using cme::COLOR_MODEL_COUNT;
static int red = 255, green = 0, blue = 0, alpha = 255, thickness = 9;
int tolerance = 25;
static float finalVal = -1;
int indexToSlid = -1;
void run_pipeline(bool save)   // Helper function to apply filters
{
    g_img->cpy_current_ForSlider(true);   // current = الأصل (مش آخر معاينة)
    if (save) g_img->store_state();       // الـ undo يرجع للأصل

    switch (Save_Filter)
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

bool Draw_Buttoms_of_Filters()
{
    if (!g_img) return false;

    if (!The_Last_Cpy_img)
    {
        g_img->cpy_current_ForSlider(false); // Slider = الأصل قبل أي فلتر
        The_Last_Cpy_img = true;
    }

    // بيبدأ من الأصل ويطبق الفلتر المختار + البرايتنس + الكونتراست مرة واحدة
    // save=true: بيحفظ الأصل في الـ undo قبل التطبيق

    ImGui::Dummy(vertical_offset);

    if (ImGui::Button("Save Filter", ImVec2(150, 50)))
    {
        bool changed = (Save_Filter != -1) || Bright != 0 || contrast != 1;
        if (changed)
        {
            p_img->store_state();
            run_pipeline(true);
            g_img->cpy_current_ForSlider(false); // Slider = النتيجة الجديدة (أساس للفلتر الجاي)
        }
        Save_Filter = -1;
    }

    ImGui::Dummy(vertical_offset);
    if (ImGui::Button("Grayscale", ImVec2(150, 50)))   { Save_Filter = 0; run_pipeline(false); }

    ImGui::Dummy(vertical_offset);
    if (ImGui::Button("Inversion", ImVec2(150, 50)))   { Save_Filter = 1; run_pipeline(false); }

    ImGui::Dummy(vertical_offset);
    if (ImGui::Button("Sepia", ImVec2(150, 50)))       { Save_Filter = 2; run_pipeline(false); }

    ImGui::Dummy(vertical_offset);
    if (ImGui::Button("threshold", ImVec2(150, 50)))   { Save_Filter = 3; run_pipeline(false); }

    ImGui::Dummy(vertical_offset);
    if (ImGui::Button("R_color_Iso", ImVec2(150, 50))) { Save_Filter = 5; run_pipeline(false); }

    ImGui::Dummy(vertical_offset);
    if (ImGui::Button("G_color_Iso", ImVec2(150, 50))) { Save_Filter = 6; run_pipeline(false); }

    ImGui::Dummy(vertical_offset);
    if (ImGui::Button("B_color_Iso", ImVec2(150, 50))) { Save_Filter = 7; run_pipeline(false); }

    return true;
}

bool Draw_Buttoms_of_Resize()
{
    if (!g_img) return false;

    auto transform = ui_colors::TransformPalette();  // sabour

    ImGui::Dummy(vertical_offset);// Vertical space

    if (icon_button_pal("##Vertictal Mirror", ToolIcon::TI_FLIP_V, transform, false,"Vertical Mirror", ImVec2(60, 60), 35))
    {
        g_img->V_Mirror_gui();
        p_img->V_Mirror_gui();                      // 3bSabour history Brush
        p_img->update_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->update_texture(g_tex);
        g_img->update_texture(g_mask_tex, 1);
    }
    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();
    if (icon_button_pal("##Horizontal Mirror", ToolIcon::TI_FLIP_H, transform, false,"Horizontal Mirror", ImVec2(60, 60), 35))
    {
        g_img->H_Mirror_gui();
        p_img->H_Mirror_gui();                      // 3bSabour history Brush
        p_img->update_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->update_texture(g_tex);
        g_img->update_texture(g_mask_tex, 1);
    }

    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();

  //  if (ImGui::Button("Rotate 90 cw", ImVec2(200, 50)))
   // if (icon_button_pal("##rotate_ccw", TI_ROTATE_CW,false, "Rotate counterclockwise", ImVec2(100, 100), 40))
    if (icon_button_pal("##Rotate CounterClockWise", ToolIcon::TI_ROTATE_CCW, transform, false,"Rotate CounterClockwise", ImVec2(60, 60), 35))
    {
        p_img->Rotate(0);       // 3bSabour history Brush
        g_img->Rotate(0);
        p_img->to_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex, 1);
    }
    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();
    if (icon_button_pal("##Rotate ClockWise", ToolIcon::TI_ROTATE_CW, transform, false,"Rotate Clockwise", ImVec2(60, 60), 35))
    {
        p_img->Rotate(1);            // 3bSabour history Brush
        g_img->Rotate(1);
        p_img->to_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex, 1);
    }

    ImGui::Dummy(vertical_offset);
    Draw_Float_Slider("Zoom", &zoom, 0.25f, 4.0f);
    ImGui::Dummy(vertical_offset);
    ImGui::Dummy(ImVec2(50,0));
    ImGui::SameLine();
        if (icon_button_pal("##Reset Zoom", ToolIcon::TI_RESET_ZOOM, transform, false,"Reset Zoom", ImVec2(80, 80), 50))
        {
            zoom = 1.0f;
            offsetX = 0.0f;
            offsetY = 0.0f;
        }
         ImGui::Dummy(vertical_offset);        

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f,0.25f,0.25f,1.0f));   // Arrows Color

         ImGui::Dummy(ImVec2(45,0));
         ImGui::SameLine();
        if (ImGui::ArrowButton("##up", ImGuiDir_Up))    offsetY -= 30.0f;
         ImGui::Dummy(ImVec2(0,5));
         ImGui::Dummy(ImVec2(13,0));
        ImGui::SameLine();
        if (ImGui::ArrowButton("##left", ImGuiDir_Left))
        {
            offsetX -= 30.0f;
        }
         ImGui::SameLine();
         ImGui::Dummy(ImVec2(1,0));
         ImGui::SameLine();
        if (ImGui::ArrowButton("##right", ImGuiDir_Right))
        {
            offsetX += 30.0f;
        }

        // zooming sabour
         ImGui::Dummy(ImVec2(0,5));
         ImGui::Dummy(ImVec2(45,0));
         ImGui::SameLine();
        if (ImGui::ArrowButton("##down", ImGuiDir_Down)) offsetY += 30.0f;
    
    ImGui::PopStyleColor();

    return true;
}

static bool show_mask = false;

bool Draw_Buttoms_of_select()
{
    if (!g_img) return false;
    auto transform = ui_colors::TransformPalette();  // sabour
//     if(!Reset_The_Shape)
//  {select_the_shap=-1; Reset_The_Shape=true;}

        ImGui::Dummy(vertical_offset);// Vertical space

    if ( icon_button_pal("##Rectangle Selection", ToolIcon::TI_SELECT_RECT, transform, false,"ٌRectangle Selection", ImVec2(80, 80), 50) || select_the_shap == 1)
    {
        select_the_shap = 1;
        if (Take_Two_pos())
        {
            show_mask = false;
            g_img->rec_selection(sel_x1, sel_y1, sel_x2, sel_y2);
            g_img->to_texture(g_mask_tex, 1);
        }
    }

        ImGui::SameLine();
        ImGui::Dummy(ImVec2(1,0));
        ImGui::SameLine();

    if ( icon_button_pal("##Circle Selection", ToolIcon::TI_SELECT_ELLIPSE, transform, false,"ٌCircle Selection", ImVec2(80, 80), 50) || select_the_shap == 2)
    {
        select_the_shap = 2;
        if (Take_Two_pos())
        {
            show_mask = false;
            g_img->circle_selection(sel_x1, sel_y1, sel_x2, sel_y2);
            g_img->to_texture(g_mask_tex, 1);
        }
    }

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(1,0));
    ImGui::SameLine();

    if (icon_button_pal("##Polygon Selection", ToolIcon::TI_SELECT_POLYGON, transform, false,"ٌPolygon Selection", ImVec2(80, 80), 50) || select_the_shap == 3)
    {
        select_the_shap = 3;

        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right))
        {
            show_mask = false;
            g_img->polygon_selection();
            poly.clear();       // Stop drawing the lines
            g_img->clear_polygon();
            Num_clecked = 0;
            g_img->to_texture(g_mask_tex, 1);
        }

        if (Take_One_pos())
        {
            poly.push_back(point(sel_x1, sel_y1));
            g_img->add_point(sel_x1, sel_y1);
        }
    }

    ImGui::Dummy(vertical_offset);

    if (Draw_Int_Slider("Tolerance", &tolerance, 3, 80)) {}
    ImGui::Dummy(vertical_offset);

    if (icon_button_pal("##Magic Wand", ToolIcon::TI_WAND, transform, false,"ٌMagic Wand", ImVec2(80, 80), 50) || select_the_shap == 4)
    {
        select_the_shap = 4;

        if (Take_One_pos())
        {
            show_mask = false;
            g_img->narrow_magic_wand(sel_x1, sel_y1, tolerance);
            g_img->to_texture(g_tex);
            g_img->to_texture(g_mask_tex, 1);
        }
    }
    ImGui::SameLine();
    ImGui::Dummy(ImVec2(1,0));
    ImGui::SameLine();
    if (icon_button_pal("##Color Selection", ToolIcon::TI_SPRAY, transform, false,"ٌColor Selection", ImVec2(80, 80), 50) || select_the_shap == 6) //broad magic wand
    {
        select_the_shap = 6;

        if (Take_One_pos())
        {
            show_mask = false;
            g_img->broad_magic_wand(sel_x1, sel_y1, tolerance);
            g_img->to_texture(g_tex);
            g_img->to_texture(g_mask_tex, 1);
        }
    }

    ImGui::BeginDisabled( ! g_img->selection_is_applied() );

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.5f, 0.0f, 0.0f, 1.0f));

    if (ImGui::Button("Cancel Selection", ImVec2(300, 50)))
    {
        g_img->set_selection();
        g_img->to_texture(g_tex);
        Num_clecked = 0;
        g_img->to_texture(g_mask_tex, 1);
        show_mask = false;
    }
    ImGui::PopStyleColor();

    ImGui::Dummy(vertical_offset);// Vertical space

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.0f, 0.36f, 1.0f));

    if (ImGui::Button("UnSelect Area", ImVec2(300, 50)) || select_the_shap == 10)
    {
        select_the_shap = 10;
        if (Take_Two_pos())
        {
            { g_img->erase_rec(sel_x1, sel_y1, sel_x2, sel_y2); }
            g_img->to_texture(g_mask_tex, 1);
        }
    }

    ImGui::PopStyleColor();

    ImGui::Dummy(vertical_offset);

    if (show_mask)
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.4f, 0.0f, 1.0f));  // color green
    else
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.4f, 0.0f, 0.0f, 1.0f));  // color red

    if (ImGui::Button(show_mask ? "Show Mask" : "Hide Mask", ImVec2(300, 50)))
    {
        if (show_mask) { g_img->show_selection(); }
        else           { g_img->hide_selection(); }
        show_mask = !show_mask;
        g_img->to_texture(g_mask_tex, 1);           //3bSabour
    }

    ImGui::PopStyleColor();

    ImGui::Dummy(vertical_offset);

    if (ImGui::Button("Reverse Selection", ImVec2(300, 50)))
    {
        show_mask = false;
        g_img->reverse_selection();                  //3bSabour
        g_img->to_texture(g_mask_tex, 1);
    }

    ImGui::Dummy(vertical_offset);


    ImGui::EndDisabled();

    
    return true;
}

bool Draw_Buttons_Crop()
{
    if (!g_img) return false;

    ImGui::Dummy(vertical_offset);
    if (ImGui::Button("Crop_Rect", ImVec2(150, 50)) || select_the_shap == 1)
    {
        select_the_shap = 1;
        if (Take_Two_pos())
        {        
            
            g_img->Crop(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->Crop(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
            g_img->to_texture(g_tex);
            g_img->to_texture(g_mask_tex, 1);
    g_img->cpy_current_ForSlider(false);   //Solve problem of Crop
    The_Last_Cpy_img = false;
        }
    }

    return true;
}

bool Draw_Sliders()
{
    if (!g_img) return false;

    if (!Store_last_state_img)
    {
        g_img->cpy_current_ForSlider(false);
        Store_last_state_img = true;
    }

    ImGui::Dummy(vertical_offset);

    if (centered_button("Save", ImVec2(150, 45), ui_colors::Blue()))
    {
        g_img->cpy_current_ForSlider(true); // Current=Slider

        switch (indexToSlid)
        {
            case 0:
                p_img->store_state();
                g_img->apply_filter(&image::Brightness, finalVal);
                finalVal = 0;
                break;
            case 1:
                p_img->store_state();
                g_img->apply_filter(&image::contrast, finalVal);
                finalVal = 1;
                break;
            case 2:
                p_img->store_state();
                g_img->apply_filter(&image::saturation, finalVal);
                finalVal = 1;
                break;
            case 3:
                p_img->store_state();
                g_img->apply_filter(&image::Blur, finalVal);
                finalVal = 0;
                break;
            case 4:
                p_img->store_state();
                g_img->apply_filter(&image::Sharpen, sharpen);
                finalVal = 0;
                break;
            case 5:
                p_img->store_state();
                g_img->apply_filter(&image::Edge_detection, Edge_det);
                finalVal = 0;
                break;
            case 6:
                p_img->store_state();
                g_img->apply_filter(&image::Pixlate, pixlate);
                finalVal = 0;
                break;
            case 7:
                p_img->store_state();
                g_img->apply_filter(&image::Pixel_Art, Pixel_Art);
                finalVal = 0;
                break;
            default:
                break;
        }
         
        Edge_det=0;
        Pixel_Art = 1;
        pixlate   = 2;
        Bright    = 0;
        contrast  = 1;
        Satration = 1;
        sharpen   = 0;
        g_img->to_texture(g_tex);
        p_img->to_texture(p_paint_layer);
        g_img->cpy_current_ForSlider(false);
    }

    ImGui::Dummy(vertical_offset);

    if (ImGui::SliderInt("Brightness", &Bright, -255, 255))
    {
        indexToSlid = 0;
        finalVal = Bright;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Brightness, Bright);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ImGui::SliderFloat("contrast", &contrast, 0.0f, 3.0f))
    {
        indexToSlid = 1;
        finalVal = contrast;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::contrast, contrast);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ImGui::SliderFloat("saturation", &Satration, 0.0f, 3.0f))
    {
        indexToSlid = 2;
        finalVal = Satration;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::saturation, Satration);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ImGui::SliderFloat("Blur", &Blur, 1.0f, 25.0f))
    {
        indexToSlid = 3;
        finalVal = Blur;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Blur, Blur);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ImGui::SliderFloat("Sharpen", &sharpen, 0.0f, 3.0f))
    {
        indexToSlid = 4;
        finalVal = sharpen;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Sharpen, sharpen);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ImGui::SliderInt("Edge detection", &Edge_det, 0, 60))
    {
        indexToSlid = 5;
        finalVal = Edge_det;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Edge_detection, Edge_det);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ImGui::SliderInt("Pixlaate", &pixlate, 2, 30))
    {
        indexToSlid = 6;
        finalVal = pixlate;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Pixlate, pixlate);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ImGui::SliderInt("Pixel_Art", &Pixel_Art, 1, 8))
    {
        indexToSlid = 7;
        finalVal = Pixel_Art;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Pixel_Art, Pixel_Art);
        g_img->to_texture(g_tex);
    }

    return true;
}



bool Draw_paint()
{
    if (!g_img) return false;
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(float(red)/255.0f, float(green)/255.0f, float(blue)/255.0f, float(alpha)/255.0f));  // color red
    if (ImGui::Button("##Draw Circle", ImVec2(150, 50)) )
    {
        cout<<"hi"<<endl;
    }
    ImGui::PopStyleColor();


    if (ImGui::SliderInt("red", &red, 0, 255)) { p_brush->change_color(red, green, blue, alpha); }
    if (ImGui::SliderInt("green", &green, 0, 255)) { p_brush->change_color(red, green, blue, alpha); }
    if (ImGui::SliderInt("blue", &blue, 0, 255)) { p_brush->change_color(red, green, blue, alpha); }
    if (ImGui::SliderInt("alpha", &alpha, 0, 255)) { p_brush->change_color(red, green, blue, alpha); }
    if (ImGui::Button("color_picker", ImVec2(150, 50))|| select_the_shap == 20)
    {
        select_the_shap = 20;
        if (Take_One_pos())
        {
            int width = g_img->get_width();
            int idx = (sel_y1 * width + sel_x1) * 4;
        red = g_img->current_state[idx];
        green = g_img->current_state[idx + 1];
        blue = g_img->current_state[idx + 2];
        p_brush->change_color(red, green, blue, alpha);
        }

    }
      
    ImGui::Dummy(vertical_offset);

    if (ImGui::Button("Draw Circle", ImVec2(150, 50)) || select_the_shap == 80)
    {
        select_the_shap = 80;
        if (Take_Two_pos())
        {
            p_img->store_state();          // 3bSabour history Brush
            g_img->store_state();          // 3bSabour history Brush
            p_brush->Draw_Circle(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
        }
    }
    if (ImGui::Button("Draw Rectangle", ImVec2(150, 50)) || select_the_shap == 81)
    {
        select_the_shap = 81;
        //draw_shape = RECTANGLE;
        if (Take_Two_pos())
        {
            p_img->store_state();          // 3bSabour history Brush
            g_img->store_state();          // 3bSabour history Brush
            p_brush->Draw_Rectangle(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
        }
    }
    if (ImGui::Button("Draw square", ImVec2(150, 50)) || select_the_shap == 82)
    {
        select_the_shap = 82;
        if (Take_Two_pos())
        {
            p_img->store_state();          // 3bSabour history Brush
            g_img->store_state();          // 3bSabour history Brush
            p_brush->Draw_Square(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
        }
    }
    ImGui::Dummy(vertical_offset);

    if (ImGui::SliderInt("thickness", &thickness, 1, 300)) { p_brush->change_thic(thickness); }
    if (ImGui::Button("Draw ring", ImVec2(150, 50)) || select_the_shap == 83)
    {
        select_the_shap = 83;
        if (Take_Two_pos())
        {
            p_img->store_state();              // 3bSabour history Brush
            g_img->store_state();              // 3bSabour history Brush
            p_brush->Draw_ring(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
        }
    }

    if (ImGui::Button("Draw rec edg", ImVec2(150, 50)) || select_the_shap == 84)
    {
        select_the_shap = 84;
        if (Take_Two_pos())
        {
            p_img->store_state();              // 3bSabour history Brush
            g_img->store_state();              // 3bSabour history Brush
            p_brush->Draw_Rectangle_edg(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
        }
    }

    if (ImGui::Button("Draw sq edg", ImVec2(150, 50)) || select_the_shap == 85)
    {
        select_the_shap = 85;
        if (Take_Two_pos())
        {
            p_img->store_state();              // 3bSabour history Brush
            g_img->store_state();              // 3bSabour history Brush
            p_brush->Draw_Square_edg(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
        }
    }


    


    if (ImGui::Button("Draw Line", ImVec2(150, 50)) || select_the_shap == 3)
    {
        select_the_shap = 3;
        if (Take_Two_pos())
        {
            p_img->store_state();              // 3bSabour history Brush
            g_img->store_state();              // 3bSabour history Brush
            p_brush->draw_line(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
            poly.clear(); 
        }
    }
    
    return true;
}

bool Draw_Buttoms_of_Color_Model()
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
            if (to_cmc_state(g_cmc_model) >= 0)   // CMYK مش مدعوم لسه
            {
                refresh_cmc_preview();
                g_cmc_open = true;
            }
        }
        ImGui::PopID();
    }
    return true;
}