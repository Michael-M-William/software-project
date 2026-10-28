#include "selection.h"
#include "image.h"
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <cmath>

using namespace std;

void selection::reset_selection()
{  
    for(int i = 0 ; i < height ; i++)
     {  
        for(int j = 0 ; j < width ; j++)
         {pixel_is_selected[i][j] = 0 ;}
     }    
    return;     
}

void selection::set_selection()
{
    for(int i = 0 ; i < height ; i++)
     {  
        for(int j = 0 ; j < width ; j++)
         {pixel_is_selected[i][j] = 1 ;}
     }    
    return;
}

void selection::area_selection(int x, int y)
{
    reset_selection();
}

void selection::rec_selection(int x1 , int y1 , int x2 , int y2)
{ 
    reset_selection();

   int y_max = y1 > y2 ? y1 : y2 ;
   int x_max = x1 > x2 ? x1 : x2 ;
   int y_min = y1 < y2 ? y1 : y2 ;
   int x_min = x1 < x2 ? x1 : x2 ;
   for(int i = 0 ; i < height ; i++)
   {
    for(int j= 0 ; j < width ; j++)
    {
        if( (i <= y_max && i >=y_min) && (j <= x_max && j>= x_min) )
            pixel_is_selected[i][j] = 1 ;
    }
   }
}

void selection::circle_selection(int x0 , int y0 , int x1 , int y1)
    {
        reset_selection();
        //x0 , y0  are the center
        //x1 , y1 random point on the circumference
        int r_squared = (x0-x1)*(x0-x1) + (y0-y1)*(y0-y1) ;
        int r = floor(sqrt(r_squared));
        int x_min = max(0,x0-r);  //j
        int y_min = max(0,y0-r);  //i
        int y_max = min(height,y0+r+1);
        int x_max = min(width,x0+r+1);

        // shaping bounds of the square holds the circle and looping to get points acheive circle equation

        for(i = y_min ; i < y_max ; i++)    // moving around rows is on y-axis
        {
            for(int j = x_min ; j < x_max ; j++ ) //moving around coloms is on x-axis
            {
                int d = (j-x0)*(j-x0) + (i-y0)*(i-y0) ; //point distance from center
                if( d <= r_squared )
                    {pixel_is_selected[i][j] = 1 ;}
            }
        }
        return;
    }
void selection::add_point(int x , int y)
{
    point p; p.x = x ; p.y = y; polygon.push_back(p); n++;  
}

void clear_polygon() { polygon.clear(); }

void  selection::polygon_selection(vector<point> polygon)
{
    reset_selection();

}






