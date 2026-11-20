#include <iostream>
#include "stb_image.h"
#include "image.h"
#include "history.h"
    using namespace std;
    void image::Grayscale()
    {
        store_state(current_state,height,width);
        conv_1d_3d();
       for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                     if(pixel_is_selected[i][j])
                     {
                       unsigned char r,g,b;
                       r=pix[i][j][0];
                       g=pix[i][j][1];
                       b=pix[i][j][2];
                       unsigned char gray=static_cast<unsigned char>(0.2126*r+0.7152*g+0.0722*b);
                       pix[i][j][0]=gray;
                       pix[i][j][1]=gray;
                       pix[i][j][2]=gray;
                     }  
                   }
           }
        conv_to_1d();
    }
    void image::sepia()
     {
         store_state(current_state,height,width);
         conv_1d_3d();
       for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                    if(pixel_is_selected[i][j])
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
          conv_to_1d();
     }
    void image::threshold()
     {
         store_state(current_state,height,width);
         conv_1d_3d();
          for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                    if(pixel_is_selected[i][j])
                     {
                       unsigned char r,g,b;
                       r=pix[i][j][0];
                       g=pix[i][j][1];
                       b=pix[i][j][2];
                       unsigned char gray=static_cast<unsigned char>(0.2126*r+0.7152*g+0.0722*b);
                       unsigned char t=(gray>=128)?255:0;
                       pix[i][j][0]=t;
                       pix[i][j][1]=t;
                       pix[i][j][2]=t;
                     }
                   }
           }
          conv_to_1d();
     }
    void image::contrast(float k)
     {
         store_state(current_state,height,width);
         conv_1d_3d();
         if(k==1) return;   //No change;
         for(int i=0;i<height;i++)
             {
                 for(int j=0;j<width;j++)
                     {
                       if(pixel_is_selected[i][j])
                       {
                        int r,g,b;
                        r=(pix[i][j][0]-128)*k+128;
                        g=(pix[i][j][1]-128)*k+128;
                        b=(pix[i][j][2]-128)*k+128;
                        if(r>255)r=255;
                        if(r<0)r=0;
                        if(g>255)g=255;
                        if(g<0)g=0;
                        if(b>255)b=255;
                        if(b<0)b=0;
                        pix[i][j][0]=static_cast<unsigned char>(r);
                        pix[i][j][1]=static_cast<unsigned char>(g);
                        pix[i][j][2]=static_cast<unsigned char>(b);
                        }
                     }
             }
          conv_to_1d();
     }
    void image::color_channel_isolation(unsigned char Color)
     {
         store_state(current_state,height,width);
         conv_1d_3d();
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
          conv_to_1d();
     }
    void image::saturation(float k)
     {
         store_state(current_state,height,width);
         conv_1d_3d();
          for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                    if(pixel_is_selected[i][j])
                    {
                       int r,g,b;
                       r=pix[i][j][0];
                       g=pix[i][j][1];
                       b=pix[i][j][2];
                       float gray=0.2126*r+0.7152*g+0.0722*b;
                       r=(r-gray)*k+gray;
                       g=(g-gray)*k+gray;
                       b=(b-gray)*k+gray;
                       if(r>255)r=255;
                       if(r<0)r=0;
                       if(g>255)g=255;
                       if(g<0)g=0;
                       if(b>255)b=255;
                       if(b<0)b=0;
                       pix[i][j][0]=static_cast<unsigned char>(r);
                       pix[i][j][1]=static_cast<unsigned char>(g);
                       pix[i][j][2]=static_cast<unsigned char>(b);
                    }
                   }
           }
          conv_to_1d();
     }
    void image::Color_inversion()
    {
        store_state(current_state,height,width);
        conv_1d_3d();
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
         conv_to_1d();
    }
    void image::Mean_Blur()
    {
      store_state(current_state,height,width);
        conv_1d_3d();
         signed char**kernel=new signed char*[5];
         for(int i=0;i<5;i++)
             {
                 kernel[i]=new signed char[5];
                 for(int j=0;j<5;j++)
                     kernel[i][j]=1;
             }
         convolution(5,kernel,25);
         conv_to_1d();
         for (int i=0; i<5;i++)
         delete[]kernel[i];
         delete[]kernel;
    }
    void image::Gaussian_Blur()
    {
      store_state(current_state,height,width);
        conv_1d_3d();
         signed char**kernel=new signed char*[5];
         for(int i=0;i<5;i++)
             {
                 kernel[i]=new signed char[5];
             }
         signed char temp[5][5]={
        {1,4,7,4,1},
        {4,16,26,16,4},
        {7,26,41,26,7},
        {4,16,26,16,4},
        {1,4,7,4,1}
         };
        for(int i=0;i<5;i++)
            {
                for(int j=0;j<5;j++)
                    {
                        kernel[i][j]=temp[i][j];
                    }
            }
         convolution(5,kernel,273);
         conv_to_1d();
         for (int i=0; i<5;i++)
         delete[]kernel[i];
         delete[]kernel;
    }
    void image::Sharpen()
    {
        store_state(current_state,height,width);
        conv_1d_3d();
        signed char**kernel=new signed char*[3];
         for(int i=0;i<3;i++)
             {
                 kernel[i]=new signed char[3];
             }
         signed char temp[3][3]={
        {0,-1,0},
        {-1,5,-1},
        {0,-1,0}
         };
        for(int i=0;i<3;i++)
            {
                for(int j=0;j<3;j++)
                    {
                        kernel[i][j]=temp[i][j];
                    }
            }
         convolution(3,kernel,1);
         conv_to_1d();
         for (int i=0; i<3;i++)
         delete[]kernel[i];
         delete[]kernel;
    }
    void image::Brightness(int beta)
    {
        //   beta>0      Increase brightness
        //   beta<0      Decrease brightness
        //   beta=0      No change
        store_state(current_state,height,width);
        conv_1d_3d();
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
         conv_to_1d();
    }
