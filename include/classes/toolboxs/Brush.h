#pragma once
#include "image.h"
class brush 
{

    private:
    int height ,width ;
    int thic;
    unsigned char r=0 ,g=0 ,b=0,T=0;
    image * img ;
    public:
    brush(image*& ii);
    void change_color(int rr,int gg,int bb, int tt);
    void change_thic (int);

    void color_picker(int x , int y,unsigned char* i);

    void draw_line(int x0 , int y0 , int x1 , int y1);          // half done
    
    void Draw_Circle(int x0 , int y0 , int x1 , int y1);        // done
    void Draw_ring(int x0 , int y0 , int x1 , int y1);
   
    void Draw_Rectangle(int x0 , int y0 , int x1 , int y1);           // done
    void Draw_Rectangle_edg(int x0 , int y0 , int x1 , int y1);       // done

    void Draw_Square(int x0 , int y0 , int x1 , int y1);         // done
    void Draw_Square_edg(int x0 , int y0 , int x1 , int y1);     // done
     
    void Draw_ellipse(int x0 , int y0 , int x1 , int y1);       
    void Draw_ellipse_edg(int x0 , int y0 , int x1 , int y1); 


    void undo();
    void redo();
    void store_state();
    void store_dummy();
    void remove_changes();

};