#include "image.h"
#include <iostream>
#include <cmath>

using namespace std;

void image::v_mirror()      // swap left half with right half
{
    for(int i = 0 ; i < height ; i++ )
    {
        for(int j = 0 ; j < width/2 ; ++j )
        {
            unsigned char* temp = pix[i][j];
            pix[i][j] = pix[i][width-1-j];
            pix[i][width-1-j] = temp;   
        }
    }
}

void image::h_mirror()              // swap upper and lower halves of the image
{
    for(int i = 0 ; i < height/2 ; i ++)
    {
        for(int j = 0 ; j < width ; ++j)
        {
            unsigned char* temp = pix[i][j];
            pix[i][j] = pix[height-1-i][j];
            pix[height-1-i][j] = temp;
        }
    }
}

void image::H_Mirror_gui()
{         
    
    set_selection();           // no meaning for old selection after rotation
    history->store_state(current_state,height,width,channels,Was_Resize);
    conv_1d_3d();
    h_mirror();
    conv_to_1d();
}

void image::V_Mirror_gui()
{ 
    set_selection(); 
    history->store_state(current_state,height,width,channels,Was_Resize);
    conv_1d_3d();
    v_mirror();
    conv_to_1d();
}
/*
void image::rotate_90_clockwise()
{  
    set_selection(); 
    history->store_state(current_state,height,width,channels,Was_Resize);
    conv_1d_3d();
    Transpose();
    v_mirror();
    conv_to_1d();
}

void image::rotate_90_ccw()
{   
    set_selection(); 
    store_state(current_state,height,width);
    conv_1d_3d();
    v_mirror(); 
    Transpose();
    conv_to_1d() ;
}
    */

void image::Rotate(bool direction)      
{
    history->store_state(current_state,height,width,channels,Was_Resize);
    conv_1d_3d();
    set_selection();            // no meaning for old selection after rotation

    int new_height = width;
    int new_width = height;
    unsigned char*** temp = pix;
    pix = new unsigned char**[new_height];
   // pixel_is_selected = new bool*[new_height];
        for(int i = 0 ; i< new_height ; i++)
        {
            pix[i] = new unsigned char*[new_width];
           // pixel_is_selected[i] = new bool[new_width];
        }

    for(int i = 0 ; i< new_height; i++)
    {
        for(int j = 0 ; j< new_width; j++)
        {
           pix[i][j] = new unsigned char[channels];
        }
    }

    for(int i = 0 ; i< new_height; i++)
    {
        for(int j = 0 ; j< new_width; j++)
        {
            for(int k = 0 ; k< channels;++k)
            {
                if(direction == CW)
                {pix[i][new_width-1-j][k] = temp[j][i][k];}
                else
                {pix[new_height-1-i][j][k] = temp[j][i][k];}
            }
        }
    }

    for(int i = 0 ; i< height; i++)
    {
        for(int j = 0 ; j< width; j++)
        {
           delete[] temp[i][j];
        }
        delete[] temp[i];
    }
    delete[] temp;

    height = new_height;     // Swap height with width
    width = new_width;

    conv_to_1d();
}

void image::Crop(int x1 , int y1 , int x2 , int y2)
{ 
    history->store_state(current_state,height,width,channels,Was_Resize);
    conv_1d_3d();

   int y_max = y1 > y2 ? y1 : y2 ;
       y_max = min(height,y_max+1);
   int x_max = x1 > x2 ? x1 : x2 ;
       x_max = min(width,x_max+1);  
   int y_min = y1 < y2 ? y1 : y2 ;
       y_min = max(0,y_min);
   int x_min = x1 < x2 ? x1 : x2 ;
       x_min = max(0,x_min); 
    
    int dy = abs(y_max - y_min ) +1;
    int dx = abs(x_max - x_min ) +1;

    unsigned char*** temp = pix;

    pix = new unsigned char** [dy];

    for(int i = 0 ; i < dy ; i++ )
        pix[i] = new unsigned char*[dx];
    
    for(int i = 0 ; i < dy ; i++)
    {
     for(int j= 0 ; j < dx ; j++)
     {
        pix[i][j] = new unsigned char[channels];
     }
    }

   for(int i = 0 ; i < dy ; i++)
   {
    for(int j= 0 ; j < dx ; j++)
    {
        for(int k =0 ; k < channels ; k++)
        {
            pix[i][j][k] = temp[i+y_min][j+x_min][k];
        }
    }
   }

   for(int i = 0 ; i< height; i++)
    {
        for(int j = 0 ; j< width; j++)
        {
           delete[] temp[i][j];
        }
        delete[] temp[i];
    }
    delete[] temp;

    height = dy;     
    width = dx;
    set_selection();
    conv_to_1d();

}