#pragma once
#include "stb_image.h"

class image{
    private:
        int width;
        int height ;
        int channels;
        unsigned char* img;
        unsigned char** flow; // stake of img for undo and redo
    
    public:
    image();
    
    //show
    // RGB
        void red_view();
        void green_view();
        void blue_view();
    //CMYK
    //HSV
    //YUV / YCbCr
    //ALFA chanel
    //binary

    //Resizing & Reshaping 
    void Resize();
    void Crop();
    void Rotate();
    void Flip();
    void h_Mirror();
    void V_Mirror();

    //Editing Tools
    void Undo();
    void Redo();
    void draw();
    void select();
    void copy();
    void past();


    //filter
    void Grayscale();
    void Color_inversion();
    void Blur();
    void Sharpen();
    void brightness();


    //Extraction
    void save_as_jpg();
    void save_as_JPEG();
    void save_as_PNG();
    void save_as_GIF();
    void save_as_RAW();




};