#pragma once
#include <vector>
using namespace std;

// selection is to get points from user by mouse 
// we return an area of color similarity to the input 
// i should return a boolean of the area of interest due to the whole image
// filters from now on is to change the selected area only
// so Ahmed must check the boolean of each pixel to determine editing it or not
class selection 
{
private :
    struct point
    {
       int x;
       int y;
    }; 
    vector<point> polygon;
    int n ;  // number of polygon points

public :

    void add_point(int x , int y) ;   // collects polygon vertices
    void polygon_selection(point * polygon);
    void clear_polygon();

    void area_selection(int x, int y);  // selects neighbour pixels of similar colors  
    void rec_selection(int x1 , int y1 , int x2 , int y2); // rec needs two points 
    void circle_selection(int x0 , int y0 , int x1 , int y1);  // first is center and second is circumference point

    void reset_selection(); 
    void set_selection(); 
    
};
