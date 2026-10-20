#pragma once
#include "stb_image.h"

class image{
    protected:
        int width;
        int height ;
        int channels;
        char* URL;
       enum {R=0,G,B};
       enum {Y=0,U,V};
       enum {RGB=0,YUV,HSV};
        //RGB** pix
        //pix[x][y].r;   //strcut  
        //pix[x][y][r];  //3d      
        unsigned char*** pix;//3d arr of rgb
        unsigned char* img;
        unsigned char** flow; // stake of img for undo and redo
        
        void copy_URL(char[]);
        void get_URL();
        bool change_URL();//only chang URL
    public:
    //constructors
    
    image(char*);
    image();
    void change_image();
    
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
    void Brightness(int beta);
    void contrast(float k);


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
    void sepia();
    void threshold();
    void color_channel_isolation(color c);
    void saturation(float k);
     
    //Extraction
    void Save_as_jpg();
    void Save_as_JPEG();
    void Save_as_PNG();
    void Save_as_GIF();
    void Save_as_RAW();
    void Save_as_WebP();




};
