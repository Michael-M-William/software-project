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
      for(int i=0;i<height;i++)
            {
                for(int j=0;j<width;j++)
                    {
                        for(int color=0;color<3;color++)
                            {
                                pix[i][j][color]=255-pix[i][j][color]; 
                            }
                    }
            }
    }
    void image::Blur()
    {

    }

    void image::Sharpen()
    {
        
    }
    void image::Brightness(int beta)
    {
        //   beta>0      Increase brightness
        //   beta<0      Decrease brightness
        //   beta=0      No change
      for(int i=0;i<height;i++)
            {
                for(int j=0;j<width;j++)
                    {
                        for(int color=0;color<3;color++)
                            {
                                int NewValue=pix[i][j][color]+beta;
                                if(NewValue<0)NewValue=0;
                                if(NewValue>255)NewValue=255;
                                pix[i][j][color]=static_cast<unsigned char>(NewValue);
                            }
                    }
            }
    }
