
// #pragma once
// #include <vector>
// using namespace std;

// // Get points from user by mouse 
// // Returns a boolean of the area of interest due to the whole image
// // Changes from now on is for selected area only
// // Check the boolean state of each pixel to determine editing it or not
// class selection 
// {
// public :
//     bool selection_is_on;
//     struct point
//     {
//        int x;
//        int y;
//        point(){x=0;y=0;}
//        point(int Val1,int Val2  ){x=Val1 ; y=Val2;}
//     }; 
//     vector<point> polygon;
//     int n ;  // number of polygon points

// public :

//     void add_point(int x , int y) ;   // collects polygon vertices
//     void polygon_selection(vector<point>& polygon);
//     void clear_polygon();

//     void narrow_magic_wand(int x, int y);  // selects neighbour pixels of similar colors  
//     void broad_magic_wand(int x, int y);  // selects every similar pixel in color in the whole image

//     void rec_selection(int x1 , int y1 , int x2 , int y2); // rec needs two points 
//     void circle_selection(int x0 , int y0 , int x1 , int y1);  // first is center and second is point on circumference 

//     void reset_selection(); 
//     void set_selection(); 
//     bool reverse_selction();   //reverses pixels boolean state
    
// };
