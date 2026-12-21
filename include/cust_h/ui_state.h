#pragma once
#include "imgui.h"
#include "image.h"
#include "brush.h"
#include "texture.h"
#include "CME_GUI.h"

// ---------- الصور و الـ GPU ----------
extern image*  g_img;
extern image*  p_img;
extern brush*  p_brush;
extern Texture g_tex;
extern Texture g_mask_tex;
extern Texture p_paint_layer;

// ---------- Selection / الرسم ----------
extern int    select_the_shap;
extern int    Num_clecked;
extern int    sel_x1, sel_x2, sel_y1, sel_y2;
extern float  g_scale;
extern ImVec2 origin;
extern bool   g_image_hovered;

// ---------- الفلاتر و السلايدرز ----------
extern bool   The_Last_Cpy_img;
extern bool   Store_last_state_img;
extern int    Save_Filter;
extern int    Bright;
extern float  contrast;
extern float  Satration;
extern float  Blur;
extern float  sharpen;
extern int    Edge_det;
extern int Pixel_Art;
extern int pixlate;
extern int  transparency;
extern ImVec2 vertical_offset;
extern bool Reset_The_Shape;

// ---------- Color Model ----------
extern bool            g_cmc_open;
extern cme::ColorModel g_cmc_model;
int  to_cmc_state(cme::ColorModel m);
void refresh_cmc_preview();


//_________
extern  int  g_select_tool;

//Zoom
extern float zoom ;
extern float offsetX ;
extern float offsetY ;

enum save_tag{png=0,jpeg,jpg,bmp};




enum ShapeType { NONE = -1, RECTANGLE, CIRCLE, POLYGON, SQUARE, ELLIPSE };
//static int draw_shape = NONE;

extern  bool theme_flag ;//true is dark theme , false is light theme

enum ToolId {
    //  Determine which buttom is pressed.
    TOOL_RESET=0, TOOL_CROP,
    TOOL_SELECT, TOOL_FILTERS, TOOL_RESIZE, TOOL_SLIDERS, TOOL_PAINT, TOOL_TEXT, TOOL_COLOR_MODEL
    ,TOOL_SAVE,TOOL_THEME // جديد
};