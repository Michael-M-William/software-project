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
    void sepia()
     {
       for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                       unsigned char r,g,b;
                       r=pix[i][j][0];
                       g=pix[i][j][1];
                       b=pix[i][j][2];
                       float New_r,New_g,New_b;
                       New_r=0.393*r+0.769*g+0.189*b;
                       New_g=0.349*r+0.686*g+0.168*b;
                       New_b=0.272*r+0.534*g+0.131*b;
                       if(New_r>255)New_r=255;
                       if(New_g>255)New_g=255;
                       if(New_b>255)New_b=255;
                       pix[i][j][0]=static_cast<unsigned char>(New_r);
                       pix[i][j][1]=static_cast<unsigned char>(New_g);
                       pix[i][j][2]=static_cast<unsigned char>(New_b);
                   }
           }
     }
    void threshold()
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
                       unsigned char t=(gray>=128)?255:0;
                       pix[i][j][0]=t;
                       pix[i][j][1]=t;
                       pix[i][j][2]=t;
                   }
           }
     }
    void contrast(float k)
     {
         if(k==1) return;   //No change;
         for(int i=0;i<height;i++)
             {
                 for(int j=0;j<width;j++)
                     {
                       int R,G,B;
                       R=(pix[i][j][0]-128)*k+128;
                       G=(pix[i][j][1]-128)*k+128;
                       B=(pix[i][j][2]-128)*k+128;
                       if(R>255)R=255;
                       if(R<0)R=0;
                       if(G>255)G=255;
                       if(G<0)G=0;
                       if(B>255)B=255;
                       if(B<0)B=0;
                       pix[i][j][0]=static_cast<unsigned char>(R);
                       pix[i][j][1]=static_cast<unsigned char>(G);
                       pix[i][j][2]=static_cast<unsigned char>(B);
                     }
             }
     }
    void color_channel_isolation(color Color)
     {
         for(int i=0;i<height;i++)
             {
                 for(int j=0;j<width;j++)
                     {
                       for(int c=0;c<3;c++)
                           {
                               if(Color!=c)
                                   pix[i][j][c]=0;
                           }
                     }
             }
     }
    void saturation(float k)
     {
          for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                       int R,G,B;
                       R=pix[i][j][0];
                       G=pix[i][j][1];
                       B=pix[i][j][2];
                       float gray=0.2126*R+0.7152*G+0.0722*B;
                       R=(R-gray)*k+gray;
                       G=(G-gray)*k+gray;
                       B=(B-gray)*k+gray;
                       if(R>255)R=255;
                       if(R<0)R=0;
                       if(G>255)G=255;
                       if(G<0)G=0;
                       if(B>255)B=255;
                       if(B<0)B=0;
                       pix[i][j][0]=static_cast<unsigned char>(R);
                       pix[i][j][1]=static_cast<unsigned char>(G);
                       pix[i][j][2]=static_cast<unsigned char>(B);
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
