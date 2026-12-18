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
#include "Buttons.h"

using namespace std;

void Draw_Filters(img& G_img)
{
     if(ImGui::Button("Gray Scale",ImVec2(150,50)))
     {            
      
          G_img.g_img->apply_filter(image::Grayscale);
        G_img.g_img->to_texture(G_img.g_tex);
     }
}