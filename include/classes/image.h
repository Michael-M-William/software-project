#pragma once
#include "stb_image.h"
#include "texture.h"
#include "cmodel_changer.h"
#include "cmodel_editor.h"
// #include "selection.h"
#include <vector>
#include "helper.cpp"
#include "history.h"
using namespace std;
enum {R=0,G,B};
enum {Y=0,U,V};
enum { Was_Filter = 0 , Was_Resize = 1 , Was_Dummy = 2};    // saving edit status in history to decide if recosntructing the image or not

enum {CCW=0,CW=1};
enum {michael=0,sabour=1};   // used in to_texture and update_texture functions below
struct Lab
{
    double L, a, b;
};



class selection;
class History;
//class help;

class image{
    
    friend class selection;
    friend class cmodel_changer;
    friend class cmodel_editor;
    //friend class cmodel_editor;

    protected:
    //    tool boxs

        cmodel_changer cmc;
        help hlp;

    //    void copy_URL(const char* url);
        int original_height=0;
        int original_width=0;
        int width=0;
        int height=0;
        int channels=0;
        int total=0;// total=height*width*channels;
        unsigned char color_state=RGB;//pix color type(RGB/YUV/..)
        

        char* URL=NULL;   
        
        unsigned char* img=NULL;//!!!!!!!!!!!!! only RGB  + its content always desplayed
        

        void copy_URL(const char*);
        void get_URL();
        bool change_URL();//only chang URL
        ///////////////////////////////////////////////pixel handelling
        void construct_pix();
        
        void conv_1d_3d(int h , int w);
        void conv_to_1d();
        void conv_to_1d(int h , int w);
    public:
    //constructors
    unsigned char*** pix=NULL;//3d arr of rgb
    void conv_1d_3d();
    unsigned char *current_state ;    // the image currently displayed


    image(const char*);
    image();
    image(image*);
    image(int l,int w);
    image(int l);
    void change_image();

    ~image();

    bool is_loaded() const { return pix != nullptr; }
    void change_pix(int l,int w,unsigned char rr,unsigned char gg,unsigned char bb,unsigned char alph);

    //infos
    int  get_width()  const { return width; }
    int  get_height() const { return height; }
    const char* path() const { return URL; }  
    void info();

    //show on screen
    bool to_texture(Texture& out) const;
    bool to_texture(Texture& out,bool pixel) const;   // give 0 if michael , 1 if 3bSabour using
    bool update_texture(Texture& out) const;        // it updates the displayed content without needing to allocate and deacllocate new memory for GPU
    bool update_texture(Texture& out ,bool x) const;   // does the same thing but for mask not current state
    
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
    Lab RGB_to_Lab(unsigned char R, unsigned char G, unsigned char B);


    //sliders of
    void Brightness(int beta);
    void contrast(float k);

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
    void convolution(unsigned char Size,float**kernel,int mult);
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

    //////////////////////////// History /////////////////////////
    


    unsigned char* paint_layer;       // don't use " new operator " except in constructor
    unsigned char *Slider;    // the image currently displayed

    History* history;
    int edit_type;
    void store_state(int editType = 0);    // store Filter as default
   // void store_dummy();

    bool can_undo();   // for GUI
    bool can_redo();   // GUI

    bool undo();     // undo change
    bool redo();     // redo removed change
    bool can_undo();
    bool can_redo();
    void remove_changes();    //Resets the image
    /*
    ////////////////////////////////////////////////////////////
  //3bSabour 

    //History
    unsigned char *current_state ;    // the image currently displayed
private :

    struct image_state
    {
        unsigned char *screen_shot;
        int hgt;
        int wdth;
    };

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
    void remove_changes();    //Resets the image
    bool can_undo();   // for GUI
    bool can_redo();   // GUI

    */

    //_______________________________________________//

    void Return_To_Oreginal_img();


    // Selection class

    private :
    
    bool ** pixel_is_selected ;     //  Mask to selected image Pixels

    unsigned char* mask;   // shows the selected pixels on screen over the displayed image

    int selected_pixels;
    bool selection_is_on;           //! member not function for test 
    bool wand_is_on;
    struct point
    {
       int x;
       int y;
       point() {}
       point(int xx , int yy ) : x(xx) , y(yy) {}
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
    bool reverse_selection();   //reverses Selection , returns False if no selection applied
    
    void draw_line(int,int,int,int);
    bool isLine();   // returns true a set of points foram a straight line

    void fill_area() ;
    void fill_area(int x_min, int y_min,int x_max,int y_max);
    bool is_on_line(vector<point> line , point p);
    
    void Transparency(int tolerance);    // Only Selected Area Appears 
    void remove_selected();    // Not Selected Area Appears
    bool selection_is_applied();
    void show_selection();
    void hide_selection();

    void erase_rec(int , int , int , int);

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



    public :  
    // for Color Model Editor
        unsigned char* get_pixels();
        int get_width();
        int get_height();
        image* make_copy() const;      // نسخة مستقلة بنفس الحالة (للمعاينة)
        void pix_from_state();         // current_state -> pix
        void state_from_pix();         // pix -> current_state

        void set_from_rgba(const unsigned char* buf);   // buf: RGBA8 بحجم width*height*4

};




// Get points from user by mouse 
// Returns a boolean of the area of interest due to the whole image
// Changes from now on is for selected area only
// Check the boolean state of each pixel to determine editing it or not

// class selection 
// {
//     friend class image;

    
// };
