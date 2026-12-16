#include <iostream>
#include "Brush.h"
#include <cmath>
using namespace std;


    brush ::brush(image*& ii)
    {
    img=ii;
    height =img->get_height();
    width = img->get_width();
    r = 255;
    b = 0;
    g = 0;

    thic=11;
    }


    void brush :: change_color(unsigned char rr ,unsigned char gg ,unsigned char bb )
    {
    r=rr;
    b=bb;
    g=gg;
    }

    void brush ::draw_line(int x1 , int y1 , int x2 , int y2,int thickness)
{
    int dx = abs(x2-x1);      //  dx = ∆j
    int dy = abs(y2-y1);      //  dy = ∆i

    int xdir = x2 > x1 ? 1 : -1 ;
    if( x1 == x2 ) { xdir = 0 ;}    // xdir is the direction of horizontal movement ( j axis ) 
    
    int ydir = y2 > y1 ? 1 : -1 ;
    if( y2 == y1 ) { ydir = 0 ;}   // ydir is the direction of movement on the vertical axis ( i axis )
    
    int err = dx - dy ;      // error factor of Bresenham algorihtm

    img->change_pix(y1,x1,r,g,b,255);  //starting pixel is always true , so i made it true before making any modifications in axes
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
                
        for(int i = 0 ; i < thickness ; i++)
        {
            for(int j = 0 ; j < thickness ; j++)
            {
                img->change_pix(y1+i,x1+j,r,g,b,255);
            }
        }

}
}

void brush::Draw_Circle(int x0 , int y0 , int x1 , int y1)
    {
        // if( !selection_is_on ) {return ;}
        //x0 , y0  are the center
        //x1 , y1 random point on the circumference
        int r_squared = (x0-x1)*(x0-x1) + (y0-y1)*(y0-y1) ;
        int rd = round(sqrt(r_squared));
        int x_min = max(0,x0-rd);  //j
        int y_min = max(0,y0-rd);  //i
        int y_max = min(img->get_height(),y0+rd+1);
        int x_max = min(img->get_width(),x0+rd+1);

        // shaping bounds of the square holds the circle and looping to get points acheive circle equation

        for(int i = y_min ; i < y_max ; i++)    // moving around rows is on y-axis
        {
            for(int j = x_min ; j < x_max ; j++ ) //moving around coloms is on x-axis
            {
                int d = (j-x0)*(j-x0) + (i-y0)*(i-y0) ; //point distance from center
                if( d <= r_squared )
                    {img->change_pix(i,j,r,g,b,255);}
            }
        }
        return;
    }

    void brush::undo()
    {
        img->undo();
    }
    void brush::redo()
    {
        img->redo();
    }
    void brush::store_state()
    {
        img->store_state(Was_Filter);
    }
    void brush::remove_changes()
    {
        img->remove_changes();
        for(int i = 0 ; i < height*width*4 ; i++)
                img->current_state[i] = 0;
    }

    