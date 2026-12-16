 #pragma once  
#include "image.h"

 struct img
 {   
    image *g_img=nullptr;
    Texture g_tex;
 };     

 

 void Draw_Filters(img& G_img);