#include <iostream>
#include <vector>
#include "stb_image.h"
#include "image.h"
#include "history.h"
    using namespace std;
    void image::Grayscale()
    {
        store_state(current_state);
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
         store_state(current_state);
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
                       pix[i][j][0]=calibration(New_r);
                       pix[i][j][1]=calibration(New_g);
                       pix[i][j][2]=calibration(New_b);
                     }
                   }
           }
          conv_to_1d();
     }
    void image::threshold()
     {
         store_state(current_state);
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
         store_state(current_state);
         conv_1d_3d();
         if(k==1) return;   //No change;
         for(int i=0;i<height;i++)
             {
                 for(int j=0;j<width;j++)
                     {
                       int r,g,b;
                       r=(pix[i][j][0]-128)*k+128;
                       g=(pix[i][j][1]-128)*k+128;
                       b=(pix[i][j][2]-128)*k+128;
                       pix[i][j][0]=calibration(r);
                       pix[i][j][1]=calibration(g);
                       pix[i][j][2]=calibration(b);
                     }
             }
          conv_to_1d();
     }
    void image::color_channel_isolation(unsigned char Color)
     {
         store_state(current_state);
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
         store_state(current_state);
         conv_1d_3d();
          for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                       int r,g,b;
                       r=pix[i][j][0];
                       g=pix[i][j][1];
                       b=pix[i][j][2];
                       float gray=0.2126*r+0.7152*g+0.0722*b;
                       r=(r-gray)*k+gray;
                       g=(g-gray)*k+gray;
                       b=(b-gray)*k+gray;
                       pix[i][j][0]=calibration(r);
                       pix[i][j][1]=calibration(g);
                       pix[i][j][2]=calibration(b);
                   }
           }
          conv_to_1d();
     }
    void image::Color_inversion()
    {
        store_state(current_state);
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
    void image::Blur(int k)
{
    if (k<=0) return;

    store_state(current_state);
    conv_1d_3d();
    vector<vector<long long>> integral(
        height + 1,
        vector<long long>(width + 1, 0)
    );

    int left = (k-1)/2;
    int right = k/2;

    for (int color = 0; color < 3; color++)
    {
        for (int i = 1; i <= height; i++)
        {
            for (int j = 1; j <= width; j++)
            {
                integral[i][j] =
                    pix[i-1][j-1][color]
                    + integral[i-1][j]
                    + integral[i][j-1]
                    - integral[i-1][j-1];
            }
        }
        for (int i=0;i<height;i++)
        {
            for (int j = 0; j < width; j++)
            {
                int y1=max(0,i-left);
                int y2=min(height-1,i+right);
                int x1=max(0,j-left);
                int x2=min(width-1,j+right);
                long long sum =
                    integral[y2+1][x2+1]
                    - integral[y1][x2+1]
                    - integral[y2+1][x1]
                    + integral[y1][x1];
                int area=(y2-y1+1)*(x2-x1+1);
                pix[i][j][color] =static_cast<unsigned char>(sum/area);
            }
        }
    }

    conv_to_1d();
}
    void image::Sharpen()
    {
        store_state(current_state);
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
        store_state(current_state);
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
void image::apply_filter(Filter filter)
{
    store_state(current_state);
    (this->*filter)();
}
void image::apply_filter(I_Filter filter,int val)
{
     store_state(current_state);
     (this->*filter)(val);
}
void image::apply_filter(F_Filter filter,float val)
{
     store_state(current_state);
     (this->*filter)(val);
}
void image::apply_filter_without_saving(Filter filter)
{
    conv_1d_3d();
    (this->*filter)();
    conv_to_1d();
}
void image::apply_filter_without_saving(I_Filter filter,int val)
{
     conv_1d_3d();
     (this->*filter)(val);
     conv_to_1d();
}
void image::apply_filter_without_saving(F_Filter filter,float val)
{
     conv_1d_3d();
    (this->*filter)(val);
    conv_to_1d();
}
