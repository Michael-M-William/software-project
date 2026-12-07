#include <iostream>
#include <vector>
#include "stb_image.h"
#include "image.h"
#include "history.h"
    using namespace std;
    void image::Grayscale()
    {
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
    }
    void image::sepia()
     {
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
     }
    void image::threshold()
     {
          Grayscale();
          for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                    if(pixel_is_selected[i][j])
                     {
                       unsigned char t=(pix[i][j][0]>=128)?255:0;
                       pix[i][j][0]=t;
                       pix[i][j][1]=t;
                       pix[i][j][2]=t;
                     }
                   }
           }
     }
    void image::contrast(float k)
     {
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
                       pix[i][j][0]=calibration(r);
                       pix[i][j][1]=calibration(g);
                       pix[i][j][2]=calibration(b);
                        }
                     }
             }
     }
    void image::color_channel_isolation(int Color)
     {
         for(int i=0;i<height;i++)
             {
                 for(int j=0;j<width;j++)
                     { if(pixel_is_selected[i][j])
                        {
                       for(int c=0;c<3;c++)
                           {
                               if(Color!=c)
                                   pix[i][j][c]=0;
                           }
                        }
                     }
             }
     }
    void image::saturation(float k)
     {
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
                       pix[i][j][0]=calibration(r);
                       pix[i][j][1]=calibration(g);
                       pix[i][j][2]=calibration(b);
                     }
                   }
          }
    }
    void image::Color_inversion()
    {
      for(int i=0;i<height;i++)
            {
                for(int j=0;j<width;j++)
                    {
                        if(pixel_is_selected[i][j])
                        {
                        for(int color=0;color<3;color++)
                            {
                                pix[i][j][color]=255-pix[i][j][color]; 
                            }
                        }
                    }
            }
    }
    void image::Blur(int k)
{
    if (k<=0) return;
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
                if(pixel_is_selected[i][j])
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
    }
}
    void image::Sharpen(float k)
    { 
        if(k==0)return;
         float temp[3][3]={
        {0,-1,0},
        {-1,5,-1},
        {0,-1,0}
         };
         float**I=new float*[3];
         for(int i=0;i<3;i++)
             {
                 I[i]=new float[3];
                 for(int j=0;j<3;j++)
                 {
                    if(i==1&&j==1)I[i][j]=1;
                    else I[i][j]=0;
                 }
             }
        for(int i=0;i<3;i++)
            {
                for(int j=0;j<3;j++)
                    {
                        I[i][j]=I[i][j]+k*(temp[i][j]-I[i][j]);
                    }
            }

         convolution(3,I,1);
         for (int i=0; i<3;i++)
         delete[]I[i];
         delete[]I;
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
                        if(pixel_is_selected[i][j])
                        {
                        for(int color=0;color<3;color++)
                            {
                                int NewValue=pix[i][j][color]+beta;
                                pix[i][j][color]=calibration(NewValue);
                            }
                        }
                    }
            }
    }
    void image::Edge_detection(int Thershold)
    {    
        if(Thershold==0){return;}
       Grayscale();
       signed char Kx[3][3]={{-1,0,1},{-2,0,2},{-1,0,1}};
       signed char Ky[3][3]={{-1,-2,-1},{0,0,0},{1,2,1}};
       int**Gx=convolution(Kx);
       int**Gy=convolution(Ky);
       int Max;
       magnitude(Gx,Gy,Max);
       scale(Gx,Max);
       for(int i=0;i<height;i++)
           {
               for(int j=0;j<width;j++)
                   {
                    if(pixel_is_selected[i][j])
                     {
                       unsigned char t=(pix[i][j][0]>=Thershold)?255:0;
                       pix[i][j][0]=t;
                       pix[i][j][1]=t;
                       pix[i][j][2]=t;
                     }
                   }
           }
           for(int i=0;i<height;i++)
           delete[] Gx[i];
           delete[]Gx;
           for(int i=0;i<height;i++)
           delete[] Gy[i];
           delete[]Gy;
    }
    void image::Pixlate(int k)
    {
        if(k<=1)return;
        int r_sum,g_sum,b_sum;
        for(int i=0;i<height;i+=k)
        {
            for(int j=0;j<width;j+=k)
            {   r_sum=0,g_sum=0,b_sum=0;
                for(int x=i;x<i+k;x++)
                {
                    for(int y=j;y<j+k;y++)
                    {
                        if(valid_indices(x,y))
                        {
                           r_sum+=pix[x][y][0];
                           g_sum+=pix[x][y][1];
                           b_sum+=pix[x][y][2];
                        }
                    }
                }
                for(int x=i;x<i+k;x++)
                {
                    for(int y=j;y<j+k;y++)
                    {
                        if(valid_indices(x,y))
                        {
                           pix[x][y][0]=static_cast<unsigned char>(static_cast<float>(r_sum)/(k*k));
                           pix[x][y][1]=static_cast<unsigned char>(static_cast<float>(g_sum)/(k*k));
                           pix[x][y][2]=static_cast<unsigned char>(static_cast<float>(b_sum)/(k*k));
                        }
                    }
                }
            }
        }
    }
    void image::Pixel_Art(int num)
    {if(num==1)return;
        int pixels=4;
        int h=(height+pixels-1)/pixels;
        int w=(width+pixels-1)/pixels;
        int ii=0,jj=0;
         unsigned char arr[h][w][3];
         int r_sum,g_sum,b_sum;
        for(int i=0;i<height;i+=pixels)
        {
            for(int j=0;j<width;j+=pixels)
            {   r_sum=0,g_sum=0,b_sum=0;int count=0;
                for(int x=i;x<i+pixels;x++)
                {
                    for(int y=j;y<j+pixels;y++)
                    {
                        if(valid_indices(x,y))
                        {
                           r_sum+=pix[x][y][0];
                           g_sum+=pix[x][y][1];
                           b_sum+=pix[x][y][2];
                           count++;
                        }
                    }
                }
                    if(ii<h&&jj<w){
                    arr[ii][jj][0]=static_cast<unsigned char>(static_cast<float>(r_sum)/(count));
                    arr[ii][jj][1]=static_cast<unsigned char>(static_cast<float>(g_sum)/(count));
                    arr[ii][jj][2]=static_cast<unsigned char>(static_cast<float>(b_sum)/(count));
                    }
                    jj++;
                    if(jj==w){jj=0;ii++;}
            }
        }
      
        struct colors{unsigned char red,green,blue;};
         //num=4;
        colors quantized[num*num*num];
        int counter=0;
for (int r=0;r<num;r++)
{
    for (int g=0;g<num;g++)
    {
        for (int b=0;b<num;b++)
        {
            quantized[counter].red=r*(255/(num-1));
            quantized[counter].green=g*(255/(num-1));
            quantized[counter].blue =b*(255/(num-1));
            counter++;
        }
    }
}
        for(int i=0;i<h;i++)
        {
            for(int j=0;j<w;j++)
            {
                int Min=999999;
                int index=0;
                for(int k=0;k<num*num*num;k++)
                {
                    int diff=abs((int)arr[i][j][0]-(int)quantized[k].red)+
                    abs((int)arr[i][j][1]-(int)quantized[k].green)+
                    abs((int)arr[i][j][2]-(int)quantized[k].blue);
                    if(diff<Min){Min=diff;index=k;}
                }
                arr[i][j][0]=quantized[index].red;
                arr[i][j][1]=quantized[index].green;
                arr[i][j][2]=quantized[index].blue;
            }
        }
        for(int i=0;i<height;i+=pixels)
        {
            for(int j=0;j<width;j+=pixels)
            {
              for(int x=i;x<i+pixels;x++)
              {
                for(int y=j;y<j+pixels;y++)
                {
                    if(valid_indices(x,y)&&i/pixels<h&&j/pixels<w){
                    pix[x][y][0]=arr[i/pixels][j/pixels][0];
                    pix[x][y][1]=arr[i/pixels][j/pixels][1];
                    pix[x][y][2]=arr[i/pixels][j/pixels][2];
                    }
                }
              }
            }
        }
    }
void image::apply_filter(Filter filter)
{
    store_state(current_state,height,width);
     conv_1d_3d();
     (this->*filter)();
     conv_to_1d();
}
void image::apply_filter(I_Filter filter,int val)
{
    store_state(current_state,height,width);
      conv_1d_3d();
     (this->*filter)(val);
     conv_to_1d();
}
void image::apply_filter(F_Filter filter,float val)
{
     store_state(current_state,height,width);
     conv_1d_3d();
     (this->*filter)(val);
     conv_to_1d();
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
