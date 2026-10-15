#pragma once
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

class image{
    protected:
        int width;
        int height ;
        int channels;
        //enum{R=0,G=1,B=2};
        //strcture RGB
        //RGB** pix
        //pix[x][y].r;   //strcut  
        //pix[x][y][r];  //3d      
        unsigned char*** pixel;//3d arr of rgb
        unsigned char* img;
        unsigned char** flow; // stake of img for undo and redo
    
    public:
    //constructors
    
    image(char*);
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
    void Brightness();
    void contrast();


    //Resizing & Reshaping 
    void Resize();
    void Crop();
    void Rotate();
    void Flip();
    void H_Mirror();
    void V_Mirror();

    //Editing Tools
    void Undo();
    void Redo();
    //void draw();
    void Select();
    void Copy();
    void Paste();


    //filter
    void Grayscale();
    void Color_inversion();
    void Blur();
    void Sharpen();



    //Extraction
    void Save_as_jpg();
    void Save_as_JPEG();
    void Save_as_PNG();
    void Save_as_GIF();
    void Save_as_RAW();
    void Save_as_WebP();




};