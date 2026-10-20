#pragma once
#include "stb_image.h"
#include "texture.h"
#include "history.h"
enum {R=0,G,B};
enum {Y=0,U,V};
enum {RGB=0,YUV,HSV};
class image{
    protected:
        int width=0;
        int height=0;
        int channels=0;
        int total=0;// total=height*width*channels;
        unsigned char color_state=RGB;//pix color type(RGB/YUV/..)
        

        char* URL=NULL;   
        unsigned char*** pix=NULL;//3d arr of rgb
        unsigned char* img=NULL;//!!!!!!!!!!!!! only RGB  + its content always desplayed
        unsigned char** undo=NULL; // stake of img for undo
        unsigned char** redo=NULL;//!adsbor

        friend class history;
        void copy_URL(const char*);
        void get_URL();
        bool change_URL();//only chang URL
        ///////////////////////////////////////////////pixel handelling
        void construct_pix();
        void conv_1d_3d();
        void conv_to_1d();
    public:
    //constructors
    
    image(const char*);
    image();
    void change_image();

    bool is_loaded() const { return pix != nullptr; }


    //infos
    int  get_width()  const { return width; }
    int  get_height() const { return height; }
    const char* path() const { return URL; }  
    void info();

    //show on screen
    bool to_texture(Texture& out) const;
    
    //show
        void red_view();
        void green_view();
        void blue_view();

    // RGB
        void convert_to_RGB();
        void YUV_to_RBG();

    //CMYK
    //HSV
    // void HSV_to_RBG();
    //YUV / YCbCr
    void convert_to_YUV();
    void RGB_to_YUV();



    //sliders of
    void Brightness(int beta);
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

    //test
    void print1d();
    void print3d();






};
