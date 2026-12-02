#pragma once
#include "image.h"
class brush 
{
    //thic is not use

    private:
    int height ,width ;
    int thic;
    unsigned char r=0 ,g=0 ,b=0,T=0;
    image * img ;


    public:
    brush(image*&);
    void change_color(unsigned char rr,unsigned char gg,unsigned char bb);
    void change_thikness(int beta);
    void draw_line(int x1 , int y1 , int x2 , int y2);
    void circle_selection(int x0 , int y0 , int x1 , int y1);

};