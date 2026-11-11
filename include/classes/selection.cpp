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

bool selection::reverse_selction()
{
    for(int i = 0 ; i < height ; i++)
     {  
        for(int j = 0 ; j < width ; j++)
         {pixel_is_selected[i][j] = !pixel_is_selected[i][j] ;}
     }    
    return 1;
}

void selection::narrow_magic_wand(int x, int y)
{
    if( !selection_is_on ) {return ;}
    reset_selection();
    char *temp = new char[total];
    for(int i =0 ; i < total; i++)
        { temp[i] = img[i] ; }
    
}

void selection::broad_magic_wand(int x , int y)
{
    if( !selection_is_on ) {return ;}

}

void selection::rec_selection(int x1 , int y1 , int x2 , int y2)
{ 
    if( !selection_is_on ) {return ;}
    reset_selection();

   int y_max = y1 > y2 ? y1 : y2 ;
       y_max = min(height,y_max+1);
   int x_max = x1 > x2 ? x1 : x2 ;
       x_max = min(width,x_max+1);  
   int y_min = y1 < y2 ? y1 : y2 ;
       y_min = max(0,y_min);
   int x_min = x1 < x2 ? x1 : x2 ;
       x_min = max(0,x_min); 
       
   for(int i = y_min ; i < y_max ; i++)
   {
    for(int j= x_min ; j < x_max ; j++)
    {
        pixel_is_selected[i][j] = 1 ;
    }
   }
}

void selection::circle_selection(int x0 , int y0 , int x1 , int y1)
    {
        if( !selection_is_on ) {return ;}
        reset_selection();
        //x0 , y0  are the center
        //x1 , y1 random point on the circumference
        int r_squared = (x0-x1)*(x0-x1) + (y0-y1)*(y0-y1) ;
        int r = round(sqrt(r_squared));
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

void selection::clear_polygon() { polygon.clear(); n = 0;}

void  selection::polygon_selection(vector<point>& polygon)
{
    if( !selection_is_on ) {return ;}
    reset_selection();
    if(n < 3) { cout<<"Less than 3 Points selected !\n"; return ;}

}

void selection::draw_line(int x1 , int y1 , int x2 , int y2)
{
    int dx = abs(x2-x1);      //  dx = ∆j
    int dy = abs(y2-y1);      //  dy = ∆i

    int xdir = x2 > x1 ? 1 : -1 ;
    if( x1 == x2 ) { xdir = 0 ;}    // xdir is the direction of horizontal movement ( j axis ) 
    
    int ydir = y2 > y1 ? 1 : -1 ;
    if( y2 == y1 ) { ydir = 0 ;}   // ydir is the direction of movement on the vertical axis ( i axis )
    
    int err = dx - dy ;      // error factor of Bresenham algorihtm

    pixel_is_selected[y1][x1] = 1;  //starting pixel is always true , so i made it true before making any modifications in axes
    while( x1 != x2 || y1 != y2)
    {
        int e = 2 * err ;
        if( e > -dy)
        {
            err -= dy;
            x1 += xdir ;
        }
        if( e < dx )
        {
            err += dx;
            y1 += ydir ;
        }
        pixel_is_selected[y1][x1] = 1;
    }
    return;
}

void selection::fill_area() 
{

    for(int i = 0 ; i < height ; i++)  // moving around each row
    {
        int left = 0 ; right = width-1 ;  
        bool l = 0 , r = 0;               

        while(right>=left)
        {
            // find first one followed by a zero from both sides

            if(pixel_is_selected[i][left] && !pixel_is_selected[i][left+1] )  
            {
                l = 1 ;
            }

            if(pixel_is_selected[i][right] && !pixel_is_selected[i][right-1] )
            {
                r = 1 ;
            }

            // if both sides are true that means we are on the outer boundries
            // of the polygon , so we start to fill it with ones

            if(r && l)           
            {
                while( right >= left)
                {
                    pixel_is_selected[i][left++]=1;
                }
            }

            // if only one side is true make it stop and wait for the another to be true
            // we start filling only if we are on the boundries from both sides

            if( !l ) {left++;}
            if( !r ) {right--;}    
        }
    }

    return; 
}






