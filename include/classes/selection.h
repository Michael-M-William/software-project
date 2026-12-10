/*
 #pragma once
 #include <vector>
 using namespace std;

 // Get points from user by mouse 
 // Returns a boolean of the area of interest due to the whole image
 // Changes from now on is for selected area only
 // Check the boolean state of each pixel to determine editing it or not

class Selection{
    private :
    
   // bool ** pixel_is_selected ;     //  Mask to selected image Pixels

    unsigned char* mask;   // shows the selected pixels on screen over the displayed image

    bool selection_is_on;           //! member not function for test 
    struct point
    {
       int x;
       int y;
       point() {}
       point(int xx , int yy ) : x(xx) , y(yy) {}
    }; 
    vector<point> polygon;
    vector<vector<point>> boundry;

public :
   // void cpy_current_ForSlider(bool);//! member not function for test 
   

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

    void remove_not_selected();    // Only Selected Area Appears 
    void remove_selected();    // Not Selected Area Appears
    bool selection_is_applied();
    void show_selection();
    void hide_selection();
 };
 */
