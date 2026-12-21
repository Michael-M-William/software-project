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
    
    ui_colors::PushButtonPalette(ui_colors::TransformPalette());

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

    ui_colors::PopButtonPalette();
    return true;
}

/*
bool Draw_Buttoms_of_Resize()
{
    if (!g_img) return false;
    auto transform = ui_colors::TransformPalette();  // sabour

    ImGui::Dummy(vertical_offset);// Vertical space

    if (icon_button_pal("##Vertictal Mirror", ToolIcon::TI_FLIP_V, transform, false,"Vertical Mirror", ImVec2(40, 40), 35))
    {
        select_the_shap = -1;
        g_img->V_Mirror_gui();
        p_img->V_Mirror_gui();                      // 3bSabour history Brush
        p_img->update_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->update_texture(g_tex);
        g_img->update_texture(g_mask_tex, 1);
    }
    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();
    if (icon_button_pal("##Horizontal Mirror", ToolIcon::TI_FLIP_H, transform, false,"Horizontal Mirror", ImVec2(40, 40), 35))
    {
        select_the_shap = -1;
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
    if (icon_button_pal("##Rotate CounterClockWise", ToolIcon::TI_ROTATE_CCW, transform, false,"Rotate CounterClockwise", ImVec2(40, 40), 35))
    {
        select_the_shap = -1;
        p_img->Rotate(0);       // 3bSabour history Brush
        g_img->Rotate(0);
        p_img->to_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex, 1);
    }
    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();
    if (icon_button_pal("##Rotate ClockWise", ToolIcon::TI_ROTATE_CW, transform, false,"Rotate Clockwise", ImVec2(40, 40), 35))
    {
        select_the_shap = -1;
        p_img->Rotate(1);            // 3bSabour history Brush
        g_img->Rotate(1);
        p_img->to_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex, 1);
    }
    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();
    if (icon_button_pal("##Reset Zoom", ToolIcon::TI_RESET_ZOOM, transform, false,"Reset Zoom", ImVec2(40, 40), 35))
    {
        select_the_shap = -1;
        zoom = 1.0f;
        offsetX = 0.0f;
        offsetY = 0.0f;
    }
    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();
    if (icon_button_pal("##Crop", ToolIcon::TI_CROP, transform, false,"Crop", ImVec2(40, 40), 35) || select_the_shap == 1)
    {
        select_the_shap = 1;
        g_select_tool = TOOL_CROP;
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
        if (g_img) g_img->to_texture(g_mask_tex, 1);
    }
    ImGui::Dummy(vertical_offset);
    ui_slider::Float_Slider("Zoom", &zoom, 0.25f, 4.0f);
    ImGui::Dummy(vertical_offset);       

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f,0.25f,0.25f,1.0f));   // Arrows Color

         ImGui::Dummy(ImVec2(45,0));
         ImGui::SameLine();
        if (ImGui::ArrowButton("##up", ImGuiDir_Up))   {select_the_shap = -1; offsetY += 30.0f;} 
         ImGui::Dummy(ImVec2(0,5));
         ImGui::Dummy(ImVec2(13,0));
        ImGui::SameLine();
        if (ImGui::ArrowButton("##left", ImGuiDir_Left))
        {
            select_the_shap = -1;
            offsetX += 30.0f;
        }
         ImGui::SameLine();
         ImGui::Dummy(ImVec2(1,0));
         ImGui::SameLine();
        if (ImGui::ArrowButton("##right", ImGuiDir_Right))
        {
            select_the_shap = -1;
            offsetX -= 30.0f;
        }

        // zooming sabour
         ImGui::Dummy(ImVec2(0,5));
         ImGui::Dummy(ImVec2(45,0));
         ImGui::SameLine();
        if (ImGui::ArrowButton("##down", ImGuiDir_Down))  {select_the_shap = -1; offsetY -= 30.0f;} 
    
    ImGui::PopStyleColor();

    return true;
}
*/

// ---------------------------------------------------------------------------
// Layout
//   Transform : [Flip V] [Flip H]  |  [Rotate CCW] [Rotate CW]
//   Crop      : [Crop]
//   View      : Zoom ==========o====
//               [Reset Zoom]      [ ^ ]
//                              [<] [ ] [>]      <- arrow pad (pan)
//                                  [ v ]
// ---------------------------------------------------------------------------

namespace rs_ui
{
    constexpr float BTN        = 56.0f;   // all icon buttons share one size
    constexpr float BTN_ICON   = 40.0f;
    constexpr float GAP        = 10.0f;   // between buttons of the same group
    constexpr float GROUP_GAP  = 24.0f;   // between groups on the same row
    constexpr float SECTION_GAP= 8.0f;
    constexpr float PAN_STEP   = 30.0f;
    constexpr float PAD_PAINT  = 10.0f;   // frame padding that makes arrow buttons bigger

    inline void SectionLabel(const char* text)
    {
        ImGui::Dummy(ImVec2(0, SECTION_GAP));
        ImGui::TextDisabled("%s", text);
        ImGui::Spacing();
    }
}

bool Draw_Buttoms_of_Resize()
{
    if (!g_img) return false;

    using namespace rs_ui;

    auto transform = ui_colors::TransformPalette();  // sabour
    const ImVec2 size(BTN, BTN);

    ImGui::Dummy(vertical_offset);   // Vertical space

    // ============================ Transform ==================================
    SectionLabel("Transform");

    // ---- Flip group ------------------------------------------------------
    if (icon_button_pal("##Vertictal Mirror", ToolIcon::TI_FLIP_V, transform, false,
                        "Vertical Mirror", size, BTN_ICON))
    {
        select_the_shap = -1;
        g_img->V_Mirror_gui();
        p_img->V_Mirror_gui();                      // 3bSabour history Brush
        p_img->update_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->update_texture(g_tex);
        g_img->update_texture(g_mask_tex, 1);
    }

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Horizontal Mirror", ToolIcon::TI_FLIP_H, transform, false,
                        "Horizontal Mirror", size, BTN_ICON))
    {
        select_the_shap = -1;
        g_img->H_Mirror_gui();
        p_img->H_Mirror_gui();                      // 3bSabour history Brush
        p_img->update_texture(p_paint_layer);       // 3bSabour history Brush
        g_img->update_texture(g_tex);
        g_img->update_texture(g_mask_tex, 1);
    }

    // ---- Rotate group (wider gap = visual separation from flips) ---------
    ImGui::SameLine(0, GROUP_GAP);
    if (icon_button_pal("##Rotate CounterClockWise", ToolIcon::TI_ROTATE_CCW, transform, false,
                        "Rotate CounterClockwise", size, BTN_ICON))
    {
        select_the_shap = -1;
        p_img->Rotate(0);                           // 3bSabour history Brush
        g_img->Rotate(0);
        p_img->to_texture(p_paint_layer);           // 3bSabour history Brush
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex, 1);
    }

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Rotate ClockWise", ToolIcon::TI_ROTATE_CW, transform, false,
                        "Rotate Clockwise", size, BTN_ICON))
    {
        select_the_shap = -1;
        p_img->Rotate(1);                           // 3bSabour history Brush
        g_img->Rotate(1);
        p_img->to_texture(p_paint_layer);           // 3bSabour history Brush
        g_img->to_texture(g_tex);
        g_img->to_texture(g_mask_tex, 1);
    }

    ImGui::Spacing();
    ImGui::Separator();

    // ============================== Crop =====================================
    SectionLabel("Crop");

    if (icon_button_pal("##Crop", ToolIcon::TI_CROP, transform, false,
                        "Crop", size, BTN_ICON) || select_the_shap == 1)
    {
        select_the_shap = 1;
        g_select_tool = TOOL_CROP;
        if (Take_Two_pos())
        {
            g_img->Crop(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->Crop(sel_x1, sel_y1, sel_x2, sel_y2);
            p_img->to_texture(p_paint_layer);
            g_img->to_texture(g_tex);
            g_img->to_texture(g_mask_tex, 1);
            g_img->cpy_current_ForSlider(false);    // Solve problem of Crop
            The_Last_Cpy_img = false;
        }
        if (g_img) g_img->to_texture(g_mask_tex, 1);
    }

    ImGui::Spacing();
    ImGui::Separator();

    // ============================== View =====================================
    SectionLabel("View");

    ui_slider::Float_Slider("Zoom", &zoom, 0.25f, 4.0f);
    ImGui::Spacing();

    // ---- Arrow pad geometry ----------------------------------------------
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(PAD_PAINT, PAD_PAINT));
    const float a    = ImGui::GetFrameHeight();     // arrow button size (square)
    const float step = a + 4.0f;                    // cell size incl. small gap
    ImGui::PopStyleVar();

    const float pad_w = step * 2 + a;
    const float pad_h = step * 2 + a;

    // Reset Zoom on the left, vertically centered against the arrow pad
    const ImVec2 row_start = ImGui::GetCursorPos();
    ImGui::SetCursorPos(ImVec2(row_start.x, row_start.y + (pad_h - BTN) * 0.5f));

    if (icon_button_pal("##Reset Zoom", ToolIcon::TI_RESET_ZOOM, transform, false,
                        "Reset Zoom", size, BTN_ICON))
    {
        select_the_shap = -1;
        zoom    = 1.0f;
        offsetX = 0.0f;
        offsetY = 0.0f;
    }

    // Arrow pad on the right, laid out as a cross (up / left-right / down)
    const float pad_x = row_start.x + BTN + GROUP_GAP;
    const float pad_y = row_start.y;

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.25f, 0.25f, 1.0f));   // Arrows Color
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(PAD_PAINT, PAD_PAINT));
    ImGui::PushButtonRepeat(true);
    ImGui::SetCursorPos(ImVec2(pad_x + step, pad_y));
    if (ImGui::ArrowButton("##up", ImGuiDir_Up))
    { select_the_shap = -1; offsetY += PAN_STEP; }

    ImGui::SetCursorPos(ImVec2(pad_x, pad_y + step));
    if (ImGui::ArrowButton("##left", ImGuiDir_Left))
    { select_the_shap = -1; offsetX += PAN_STEP; }

    ImGui::SetCursorPos(ImVec2(pad_x + step * 2, pad_y + step));
    if (ImGui::ArrowButton("##right", ImGuiDir_Right))
    { select_the_shap = -1; offsetX -= PAN_STEP; }

    ImGui::SetCursorPos(ImVec2(pad_x + step, pad_y + step * 2));
    if (ImGui::ArrowButton("##down", ImGuiDir_Down))
    { select_the_shap = -1; offsetY -= PAN_STEP; }

    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
    ImGui::PopButtonRepeat();

    // Move the layout cursor below the whole View block
    ImGui::SetCursorPos(ImVec2(row_start.x, pad_y + pad_h));
    ImGui::Dummy(vertical_offset);

    return true;
}

static bool show_mask = false;

/*bool Draw_Buttoms_of_select()
{
    if (!g_img) return false;
    auto transform = ui_colors::TransformPalette();  // sabour
    auto red_button = ui_colors::RedPallete();  // sabour
    auto green_button = ui_colors::GreenPallete();  // sabour

    ImGui::BeginDisabled( ! g_img->selection_is_applied() );


    if (icon_button_pal("##Cancel Selection", ToolIcon::TI_CANCEL, red_button, false,"ٌCancel Selection", ImVec2(80, 80), 50))
    {
        g_img->set_selection();
        g_img->to_texture(g_tex);
        Num_clecked = 0;
        g_img->to_texture(g_mask_tex, 1);
        show_mask = false;
    }

    if (icon_button_pal("##UNselect Area", ToolIcon::TI_REMOVE_SELECTION, red_button, false,"ٌUnselect Area", ImVec2(80, 80), 50) || select_the_shap == 10)
    {
        select_the_shap = 10;
        if (Take_Two_pos())
        {
            { g_img->erase_rec(sel_x1, sel_y1, sel_x2, sel_y2); }
            g_img->to_texture(g_mask_tex, 1);
        }
    }

    if (icon_button_pal("##Mask",show_mask ? ToolIcon::TI_MASK_ON : ToolIcon::TI_MASK_OUT,show_mask ?  green_button:red_button , false,show_mask ? "ٌShow Mask" : "Hide Mask", ImVec2(80, 80), 50))
    {
        if (show_mask) { g_img->show_selection(); }
        else           { g_img->hide_selection(); }
        show_mask = !show_mask;
        g_img->to_texture(g_mask_tex, 1);           //3bSabour
    }

    if (icon_button_pal("##Reverse Selection", ToolIcon::TI_REVERSE, transform, false,"ٌReverse Selection", ImVec2(80, 80), 50))
    {
        show_mask = false;
        g_img->reverse_selection();                  //3bSabour
        g_img->to_texture(g_mask_tex, 1);
    }

    ImGui::EndDisabled();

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
    ImGui::Dummy(ImVec2(5,0));
    ui_slider::Int_Slider("Tolerance", &tolerance, 3, 80);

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

    return true;
}
*/

// ---------------------------------------------------------------------------
// Layout
//   [ Cancel (bigger) ]  |  Edit:   [Unselect] [Mask] [Reverse]
//   Shapes: [Rectangle] [Circle] [Polygon]            <- same level
//   Smart : [Magic Wand] [Color Selection]
//           Tolerance ======o=====                    <- slider belongs to the Smart group
// ---------------------------------------------------------------------------

namespace sel_ui
{
    constexpr float BTN        = 76.0f;   // normal button size
    constexpr float BTN_ICON   = 46.0f;   // normal icon size
    constexpr float CANCEL_BTN = 92.0f;   // Cancel is slightly bigger
    constexpr float CANCEL_ICON= 58.0f;
    constexpr float GAP        = 10.0f;   // space between buttons in a group
    constexpr float GROUP_GAP  = 26.0f;   // space between groups on the same row
    constexpr float SECTION_GAP= 8.0f;    // vertical space between sections

    inline void SectionLabel(const char* text)
    {
        ImGui::Dummy(ImVec2(0, SECTION_GAP));
        ImGui::TextDisabled("%s", text);
        ImGui::Spacing();
    }
}

bool Draw_Buttoms_of_select()
{
    if (!g_img) return false;

    using namespace sel_ui;

    auto transform     = ui_colors::TransformPalette();  // sabour
    auto red_button    = ui_colors::RedPallete();        // sabour
    auto green_button  = ui_colors::GreenPallete();      // sabour

    const ImVec2 normal_size(BTN, BTN);
    const ImVec2 cancel_size(CANCEL_BTN, CANCEL_BTN);

    // ======================= ROW 1 : Cancel + Edit tools =====================
    // (all disabled until a selection exists)
    ImGui::BeginDisabled(!g_img->selection_is_applied());

    // ---- Cancel : first, slightly bigger --------------------------------
    if (icon_button_pal("##Cancel Selection", ToolIcon::TI_CANCEL, red_button, false,
                        "Cancel Selection", cancel_size, CANCEL_ICON))
    {
        g_img->set_selection();
        g_img->to_texture(g_tex);
        Num_clecked = 0;
        g_img->to_texture(g_mask_tex, 1);
        show_mask = false;
    }

    // vertical divider look: leave a gap, then center the smaller buttons
    // against the taller Cancel button
    ImGui::SameLine(0, GROUP_GAP);
    {
        const float y_shift = (CANCEL_BTN - BTN) * 0.5f;
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + y_shift);
    }

    // ---- Edit group -----------------------------------------------------
    if (icon_button_pal("##UNselect Area", ToolIcon::TI_REMOVE_SELECTION, red_button, false,
                        "Unselect Area", normal_size, BTN_ICON) || select_the_shap == 10)
    {
        select_the_shap = 10;
        if (Take_Two_pos())
        {
            g_img->erase_rec(sel_x1, sel_y1, sel_x2, sel_y2);
            g_img->to_texture(g_mask_tex, 1);
        }
    }

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Mask", show_mask ? ToolIcon::TI_MASK_ON : ToolIcon::TI_MASK_OUT,
                        show_mask ? green_button : red_button, false,
                        show_mask ? "Show Mask" : "Hide Mask", normal_size, BTN_ICON))
    {
        if (show_mask) g_img->show_selection();
        else           g_img->hide_selection();
        show_mask = !show_mask;
        g_img->to_texture(g_mask_tex, 1);           //3bSabour
    }

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Reverse Selection", ToolIcon::TI_REVERSE, transform, false,
                        "Reverse Selection", normal_size, BTN_ICON))
    {
        show_mask = false;
        g_img->reverse_selection();                  //3bSabour
        g_img->to_texture(g_mask_tex, 1);
    }

    ImGui::EndDisabled();

    ImGui::Spacing();
    ImGui::Separator();

    // ======================= ROW 2 : Shape selections ========================
    SectionLabel("Shapes");

    if (icon_button_pal("##Rectangle Selection", ToolIcon::TI_SELECT_RECT, transform, false,
                        "Rectangle Selection", normal_size, BTN_ICON) || select_the_shap == 1)
    {
        select_the_shap = 1;
        if (Take_Two_pos())
        {
            show_mask = false;
            g_img->rec_selection(sel_x1, sel_y1, sel_x2, sel_y2);
            g_img->to_texture(g_mask_tex, 1);
        }
    }

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Circle Selection", ToolIcon::TI_SELECT_ELLIPSE, transform, false,
                        "Circle Selection", normal_size, BTN_ICON) || select_the_shap == 2)
    {
        select_the_shap = 2;
        if (Take_Two_pos())
        {
            show_mask = false;
            g_img->circle_selection(sel_x1, sel_y1, sel_x2, sel_y2);
            g_img->to_texture(g_mask_tex, 1);
        }
    }

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Polygon Selection", ToolIcon::TI_SELECT_POLYGON, transform, false,
                        "Polygon Selection", normal_size, BTN_ICON) || select_the_shap == 3)
    {
        select_the_shap = 3;

        if (ImGui::IsMouseClicked(ImGuiMouseButton_Right))
        {
            show_mask = false;
            g_img->polygon_selection();
            poly.clear();                // stop drawing the lines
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

    ImGui::Spacing();
    ImGui::Separator();

    // ======================= ROW 3 : Smart selections + slider ===============
    SectionLabel("Smart Selection");

    if (icon_button_pal("##Magic Wand", ToolIcon::TI_WAND, transform, false,
                        "Magic Wand", normal_size, BTN_ICON) || select_the_shap == 4)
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

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Color Selection", ToolIcon::TI_SPRAY, transform, false,
                        "Color Selection", normal_size, BTN_ICON) || select_the_shap == 6) // broad magic wand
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

    // Slider sits directly under the two buttons it controls,
    // and spans exactly their width.
    ImGui::Spacing();
    ImGui::PushItemWidth(BTN * 2 + GAP);
    ui_slider::Int_Slider("Tolerance", &tolerance, 3, 80);
    ImGui::PopItemWidth();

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
            case 8:
                p_img->store_state();
                g_img->apply_filter(&image::Transparency, transparency);
                finalVal = 0;
            default:
                break;
        }
      //  transparency = 255;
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
    ImGui::PushItemWidth(172.0f);

    if (ui_slider::Int_Slider("Transparency", &transparency, 0, 255))
    {
        indexToSlid = 8;
        finalVal = transparency;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Transparency, transparency);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ui_slider::Int_Slider("Brightness", &Bright, -255, 255))
    {
        indexToSlid = 0;
        finalVal = Bright;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Brightness, Bright);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ui_slider::Float_Slider("Contrast", &contrast, 0.0f, 3.0f))
    {
        indexToSlid = 1;
        finalVal = contrast;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::contrast, contrast);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ui_slider::Float_Slider("Saturation", &Satration, 0.0f, 3.0f))
    {
        indexToSlid = 2;
        finalVal = Satration;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::saturation, Satration);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ui_slider::Float_Slider("Blur", &Blur, 1.0f, 25.0f))
    {
        indexToSlid = 3;
        finalVal = Blur;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Blur, Blur);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ui_slider::Float_Slider("Sharpen", &sharpen, 0.0f, 3.0f))
    {
        indexToSlid = 4;
        finalVal = sharpen;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Sharpen, sharpen);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ui_slider::Int_Slider("Edge detection", &Edge_det, 0, 60))
    {
        indexToSlid = 5;
        finalVal = Edge_det;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Edge_detection, Edge_det);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ui_slider::Int_Slider("Pixlaate", &pixlate, 2, 30))
    {
        indexToSlid = 6;
        finalVal = pixlate;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Pixlate, pixlate);
        g_img->to_texture(g_tex);
    }

    ImGui::Dummy(vertical_offset);

    if (ui_slider::Int_Slider("Pixel_Art", &Pixel_Art, 1, 8))
    {
        indexToSlid = 7;
        finalVal = Pixel_Art;
        g_img->cpy_current_ForSlider(true);
        g_img->apply_filter_without_saving(&image::Pixel_Art, Pixel_Art);
        g_img->to_texture(g_tex);
    }
    ImGui::PopItemWidth();

    return true;
}


/*
bool Draw_paint()
{
    if (!g_img) return false;
    auto transform = ui_colors::TransformPalette();  // sabour
   // auto pick_color = ui_colors::ColoredPallete();  // sabour
    ImGui::Dummy(ImVec2(20,0));
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(float(red)/255.0f, float(green)/255.0f, float(blue)/255.0f, float(alpha)/255.0f));  // color red
    if (ImGui::Button("##Color Dummy", ImVec2(80, 80)) )
    {
        cout<<"hi"<<endl;
    }
    ImGui::PopStyleColor();

    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(30,0));
    ImGui::SameLine();
    if (icon_button_pal("##Color Picker", ToolIcon::TI_COLOR_PICKER, transform, false,"ٌColor Picker", ImVec2(80, 80), 50)|| select_the_shap == 20)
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
    ImGui::Dummy(ImVec2(0,10));

    if (ui_slider::Int_Slider("Red", &red, 0, 255,RED)) { p_brush->change_color(red, green, blue, alpha); }
    if (ui_slider::Int_Slider("green", &green, 0, 255,GREEN)) { p_brush->change_color(red, green, blue, alpha); }
    if (ui_slider::Int_Slider("blue", &blue, 0, 255,BLUE)) { p_brush->change_color(red, green, blue, alpha); }
    if (ui_slider::Int_Slider("alpha", &alpha, 0, 255)) { p_brush->change_color(red, green, blue, alpha); }
  
    ImGui::Dummy(ImVec2(0,20));
    
    if (icon_button_pal("##Ring", ToolIcon::TI_RING, transform, false,"ٌCircle", ImVec2(80, 80), 50) || select_the_shap == 80)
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
    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();
    if (icon_button_pal("##Rectangle", ToolIcon::TI_RECTACLE, transform, false,"ٌRectangle", ImVec2(80, 80), 50) || select_the_shap == 81)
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
    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();

    if (icon_button_pal("##Line", ToolIcon::TI_LINE, transform, false,"ٌLine", ImVec2(80, 80), 50) || select_the_shap == 3)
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
    ImGui::Dummy(ImVec2(0,20));
    if (ui_slider::Int_Slider("Thickness", &thickness, 1, 300)) { p_brush->change_thic(thickness); }
    ImGui::Dummy(ImVec2(0,15));
    ImGui::Dummy(ImVec2(20,0));
    ImGui::SameLine();
    if (icon_button_pal("##Circle", ToolIcon::TI_CIRCLE, transform, false,"ٌCircle", ImVec2(80, 80), 50) || select_the_shap == 83)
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
    ImGui::SameLine();// Vertical space
    ImGui::Dummy(ImVec2(7,0));
    ImGui::SameLine();
    if (icon_button_pal("##Frame", ToolIcon::TI_FRAME, transform, false,"ٌFrame", ImVec2(80, 80), 50) || select_the_shap == 84)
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
    return true;
}
*/

// ---------------------------------------------------------------------------
// Layout
//   Color         : [Swatch] [Color Picker]
//                   R / G / B / Alpha sliders
//   Filled Shapes : [Circle] [Rectangle]
//   Outline Shapes: [Circle] [Frame] [Line]
//                   Thickness slider      <- belongs to the outline / line tools
// ---------------------------------------------------------------------------

namespace paint_ui
{
    constexpr float BTN        = 76.0f;
    constexpr float BTN_ICON   = 46.0f;
    constexpr float GAP        = 10.0f;
    constexpr float SECTION_GAP= 8.0f;

    inline void SectionLabel(const char* text)
    {
        ImGui::Dummy(ImVec2(0, SECTION_GAP));
        ImGui::TextDisabled("%s", text);
        ImGui::Spacing();
    }
}

bool Draw_paint()
{
    if (!g_img) return false;

    using namespace paint_ui;

    auto transform = ui_colors::TransformPalette();  // sabour
    // auto pick_color = ui_colors::ColoredPallete();  // sabour
    const ImVec2 size(BTN, BTN);

    // ============================== Color ====================================
    SectionLabel("Color");

    // ---- Current color swatch --------------------------------------------
    ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(float(red)/255.0f, float(green)/255.0f, float(blue)/255.0f, float(alpha)/255.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(float(red)/255.0f, float(green)/255.0f, float(blue)/255.0f, float(alpha)/255.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(float(red)/255.0f, float(green)/255.0f, float(blue)/255.0f, float(alpha)/255.0f));
    ImGui::Button("##Color Dummy", size);   // display only (debug cout removed)
    ImGui::PopStyleColor(3);

    // ---- Color picker (right next to the swatch) -------------------------
    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Color Picker", ToolIcon::TI_COLOR_PICKER, transform, false,
                        "Color Picker", size, BTN_ICON) || select_the_shap == 20)
    {
        select_the_shap = 20;
        if (Take_One_pos())
        {
            int width = g_img->get_width();
            int idx = (sel_y1 * width + sel_x1) * 4;
            red   = g_img->current_state[idx];
            green = g_img->current_state[idx + 1];
            blue  = g_img->current_state[idx + 2];
            p_brush->change_color(red, green, blue, alpha);
        }
    }

    // ---- RGBA sliders (belong to the color group) ------------------------
    ImGui::Spacing();
    if (ui_slider::Int_Slider("Red",   &red,   0, 255, RED))   { p_brush->change_color(red, green, blue, alpha); }
    if (ui_slider::Int_Slider("Green", &green, 0, 255, GREEN)) { p_brush->change_color(red, green, blue, alpha); }
    if (ui_slider::Int_Slider("Blue",  &blue,  0, 255, BLUE))  { p_brush->change_color(red, green, blue, alpha); }
    if (ui_slider::Int_Slider("Alpha", &alpha, 0, 255))        { p_brush->change_color(red, green, blue, alpha); }

    ImGui::Spacing();
    ImGui::Separator();

    // ============================ Filled shapes ==============================
    SectionLabel("Filled Shapes");

    if (icon_button_pal("##Ring", ToolIcon::TI_RING, transform, false,
                        "Filled Circle", size, BTN_ICON) || select_the_shap == 80)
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

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Rectangle", ToolIcon::TI_RECTACLE, transform, false,
                        "Filled Rectangle", size, BTN_ICON) || select_the_shap == 81)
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

    ImGui::Spacing();
    ImGui::Separator();

    // ========================== Outline shapes + line ========================
    SectionLabel("Outline Shapes");

    if (icon_button_pal("##Circle", ToolIcon::TI_CIRCLE, transform, false,
                        "Circle Outline", size, BTN_ICON) || select_the_shap == 83)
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

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Frame", ToolIcon::TI_FRAME, transform, false,
                        "Frame", size, BTN_ICON) || select_the_shap == 84)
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

    ImGui::SameLine(0, GAP);
    if (icon_button_pal("##Line", ToolIcon::TI_LINE, transform, false,
                        "Line", size, BTN_ICON) || select_the_shap == 3)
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

    // Thickness slider sits right under the stroke-based tools it affects
    ImGui::Spacing();
    if (ui_slider::Int_Slider("Thickness", &thickness, 1, 300)) { p_brush->change_thic(thickness); }

    ImGui::Dummy(ImVec2(0, SECTION_GAP));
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