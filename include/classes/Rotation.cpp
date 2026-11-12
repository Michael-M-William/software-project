#include "image.h"
#include <iostream>
#include <cmath>

using namespace std;

void image::v_mirror()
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

void image::h_mirror()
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
    store_state(current_state);
    conv_1d_3d();
    h_mirror();
    conv_to_1d();
}

void image::V_Mirror_gui()
{
    store_state(current_state);
    conv_1d_3d();
    v_mirror();
    conv_to_1d();
}

void image::rotate_90_clockwise()
{
    store_state(current_state);
    conv_1d_3d();
    Transpose();
    v_mirror();
    conv_to_1d();
}

void image::rotate_90_ccw()
{
    store_state(current_state);
    conv_1d_3d();
    v_mirror();
    Transpose();
    conv_to_1d();
}