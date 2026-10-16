#include <iostream>
#include "stb_image.h"
#include "image.h"
    using namespace std;
    void image::Grayscale()
    {
       for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                       unsigned char R,G,B;
                       R=pix[i][j][0];
                       G=pix[i][j][1];
                       B=pix[i][j][2];
                       unsigned char gray=static_cast<unsigned char>(0.2126*R+0.7152*G+0.0722*B);
                       pix[i][j][0]=gray;
                       pix[i][j][1]=gray;
                       pix[i][j][2]=gray;
                   }
           }
    }
    void image::Color_inversion()
    {

    }
    void image::Blur()
    {

    }

    void image::Sharpen()
    {

    }
    void image::Brightness()
    {

    }
