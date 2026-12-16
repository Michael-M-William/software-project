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
    void change_color(unsigned char rr,unsigned char gg,unsigned char bb);
    void change_thic (int);
    void draw_line(int x0 , int y0 , int x1 , int y1);          // half done
    
    void Draw_Circle(int x0 , int y0 , int x1 , int y1);        // done
    void Draw_ring(int x0 , int y0 , int x1 , int y1);
   
    void Draw_rec(int x0 , int y0 , int x1 , int y1);           // done
    void Draw_rec_edg(int x0 , int y0 , int x1 , int y1);       // done

    void Draw_squre(int x0 , int y0 , int x1 , int y1);         // done
    void Draw_squre_edg(int x0 , int y0 , int x1 , int y1);     // done
     
    void Draw_ellipse(int x0 , int y0 , int x1 , int y1);       
    void Draw_ellipse_edg(int x0 , int y0 , int x1 , int y1); 


    void undo();
    void redo();
    void store_state();
    void store_dummy();
    void remove_changes();

};