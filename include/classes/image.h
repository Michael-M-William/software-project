#pragma once
#include "stb_image.h"
#include "texture.h"
enum {R=0,G,B};
enum {Y=0,U,V};
enum {RGB=0,YUV,HSV};
class image{
    protected:
        int width;
        int height ;
        int channels;
        char* URL;
        //RGB** pix
        //pix[x][y].r;   //strcut  
        //pix[x][y][r];  //3d      
        unsigned char*** pix;//3d arr of rgb
        unsigned char* img;
        unsigned char** flow; // stake of img for undo and redo
        
        void copy_URL(char[]);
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
    int  get_width()  const { return width; }
    int  get_height() const { return height; }
    const char* path() const { return URL; }  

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
    void Blur(int k);
    void Sharpen();
    void sepia();
    void threshold();
    void color_channel_isolation(unsigned char c);
    void saturation(float k);
    typedef void (image::*Filter)();
    typedef void (image::*I_Filter)(int);
    typedef void (image::*F_Filter)(float);
    void apply_filter(Filter filter);
    void apply_filter(I_Filter filter,int val);
    void apply_filter(F_Filter filter,float val);
    void apply_filter_without_saving(Filter filter);
    void apply_filter_without_saving(I_Filter filter,int val);
    void apply_filter_without_saving(F_Filter filter,float val);
     //mathmatics
    unsigned char*** create_matrix();
    void copy_matrix(unsigned char***src);
    bool valid_indices(int i,int j);
    unsigned char calibration(int val);
    void convolution(unsigned char Size,signed char**kernel,int mult);
    void multipication(float**matrix);
    //Extraction
    void Save_as_jpg();
    void Save_as_JPEG();
    void Save_as_PNG();
    void Save_as_GIF();
    void Save_as_RAW();
    void Save_as_WebP();




};
