#pragma once
#include "stb_image.h"
#include "texture.h"
#include "cmodel_changer.h"
#include "cmodel_editor.h"
// #include "selection.h"
#include <vector>
using namespace std;
enum {R=0,G,B};
enum {Y=0,U,V};
enum {RGB=0,YUV,HSV};
enum {CCW=0,CW=1};

class selection;

class image{
    
    friend class selection;
    friend class cmodel_changer;
    friend class cmodel_editor;
    //friend class cmodel_editor;

    protected:
        
    //    void copy_URL(const char* url);
        int original_height=0;
        int original_width=0;
        int width=0;
        int height=0;
        int channels=0;
        int total=0;// total=height*width*channels;
        unsigned char color_state=RGB;//pix color type(RGB/YUV/..)
        

        char* URL=NULL;   
        unsigned char*** pix=NULL;//3d arr of rgb
        unsigned char* img=NULL;//!!!!!!!!!!!!! only RGB  + its content always desplayed
        

        void copy_URL(const char*);
        void get_URL();
        bool change_URL();//only chang URL
        ///////////////////////////////////////////////pixel handelling
        void construct_pix();
        void conv_1d_3d();
        void conv_1d_3d(int h , int w);
        void conv_to_1d();
        void conv_to_1d(int h , int w);
    public:
    //constructors
    
    image(const char*);
    image();
    image(image*);
    image(int l,int w);
    void change_image();

    bool is_loaded() const { return pix != nullptr; }
    void change_pix(int l,int w,unsigned char rr,unsigned char gg,unsigned char bb,unsigned char alph);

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
    void contrast(float k);


    //void draw();
    void Select();
    void Copy();
    void Paste();


    //filter
    void Grayscale();
    void Color_inversion();
    void Blur(int k);
    void Sharpen(float k);
    void sepia();
    void threshold();
    void color_channel_isolation(int c); //temporary test
    void saturation(float k);
    void Edge_detection(int);
    void Pixlate(int k);
    void Pixel_Art(int);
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
    void convolution(unsigned char Size,signed float**kernel,int mult);
    int** convolution(signed char kernel[3][3]);
    void magnitude(int**x,int**y,int&Max);
    void scale(int**x,int s);
    void multipication(float**matrix);
    bool unify_dimensions();
    void restore_dimensions();
    void Transpose();
    int GCD(int a ,int b);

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




  //3bSabour 

    //History

private :

    struct image_state
    {
        unsigned char *screen_shot;
        int hgt;
        int wdth;
    };
    unsigned char *current_state ;    // the image currently displayed
    unsigned char *Slider;    // the image currently displayed
    vector<image_state*> UndoFlow ;    //stores images forward sequence
    vector<image_state*> RedoFlow;   // stores  images backward sequence
    const int max_states = 25 ;
    
public :

    unsigned char * get_current_state();
   //void set_current_state(unsigned char* recent);  // use it after applying any edit implementation
    void store_state(unsigned char * recent, int h , int w);    // use it before applying any edit implementation !!
    void store_state();
    bool undo();     // undo change
    bool redo();     // redo removed change
    bool can_undo();   // for GUI
    bool can_redo();   // GUI

    void remove_changes();

    //_______________________________________________//

    void Return_To_Oreginal_img();


    // Selection class


    private :
    
    bool ** pixel_is_selected ;     //  Mask to selected image Pixels
    bool selection_is_on;           //! member not function for test 
    bool mask_is_on;             // true if image mask is displayed
    struct point
    {
       int x;
       int y;
    }; 
    vector<point> polygon;

public :
    void cpy_current_ForSlider(bool);//! member not function for test 
   

    void add_point(int x , int y) ;   // collects polygon vertices
    void polygon_selection();
    void clear_polygon();

    void narrow_magic_wand(int x, int y, int tolerance =25);  // selects neighbour pixels of similar colors  
    void broad_magic_wand(int x, int y, int tolerance =25);  // selects every similar pixel in color in the whole image

    void rec_selection(int x1 , int y1 , int x2 , int y2); // rec needs two points 
    void circle_selection(int x0 , int y0 , int x1 , int y1);  // first is center and second is point on circumference 

    void reset_selection();     // Clears the Selection , Avoids Selection Accumaltion if wasnot needed 
    void set_selection();       // Disables Selection  , Every Pixel can be modified now
    bool reverse_selction();   //reverses Selection , returns False if no selection applied
    
    void draw_line(int,int,int,int);
    bool isLine();   // returns true a set of points foram a straight line

    void fill_area() ;

    void show_selected();    // Only Selected Area Appears 
    void hide_selected();    // Not Selected Area Appears


    //Rotation

    void rotate_90_clockwise();
    void rotate_90_ccw();
    void H_Mirror_gui();
    void V_Mirror_gui();
    void v_mirror();
    void h_mirror();
    void Rotate(bool CW_or_CCW);   // 1 for CW , 0 for CCW
    void Resize();
    void Crop(int x0 , int y0 , int x1 , int y1);  

};




// Get points from user by mouse 
// Returns a boolean of the area of interest due to the whole image
// Changes from now on is for selected area only
// Check the boolean state of each pixel to determine editing it or not

// class selection 
// {
//     friend class image;

    
// };
