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
    store_state(current_state,height,width);
    conv_1d_3d();
    h_mirror();
    conv_to_1d();
}

void image::V_Mirror_gui()
{
    store_state(current_state,height,width);
    conv_1d_3d();
    v_mirror();
    conv_to_1d();
}

void image::rotate_90_clockwise()
{
    store_state(current_state,height,width);
    conv_1d_3d();
    //unify_dimensions();        // height = width = big_dim
    Transpose();
    v_mirror();
    conv_to_1d();
}

void image::rotate_90_ccw()
{
    store_state(current_state,height,width);
    conv_1d_3d();
    //unify_dimensions();
    v_mirror();

    Transpose();
    conv_to_1d() ;
}

void image::Rotate(bool direction)
{
    store_state(current_state,height,width);
    conv_1d_3d();
  //  set_selection();            // no meaning for old selection after rotation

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