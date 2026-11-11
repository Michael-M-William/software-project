#include <iostream>
#include <math.h>
#include "stb_image.h"
#include "image.h"
using namespace std;
unsigned char*** image::create_matrix()
     {
       unsigned char***New_pix=new unsigned char**[height];
      for(int i=0;i<height;i++)
          {
              New_pix[i]=new unsigned char*[width];
              for(int j=0;j<width;j++)
                  {
                      New_pix[i][j]=new unsigned char[channels];
                      for(int k=0;k<channels;k++)
                          {
                                  New_pix[i][j][k]=pix[i][j][k];
                          }
                  }
          }
       return New_pix;
     }
    void image::copy_matrix(unsigned char***src)
     {
        unsigned char***temp=pix;
        pix=src;
        for(int i=0;i<height;i++)
            {
                for(int j=0;j<width;j++)
                    {
                        delete[] temp[i][j];
                    }
                delete[] temp[i];
            }
        delete[] temp;
     }
    bool image::valid_indices(int i,int j)
     {
         if(i>=height||j>=width||i<0||j<0)return false;
       return true;
     }
    unsigned char image::calibration(int val)
     {
          if(val<0)return 0;
          if(val>255)return 255;
          return static_cast<unsigned char>(val);
     }
    void image::convolution(unsigned char Size,signed char**kernel,int mult)
     {
       unsigned char***New_pix=create_matrix();
       for(int i=0;i<height;i++)
            {
                for(int j=0;j<width;j++)
                    {
                        int R_sum=0,G_sum=0,B_sum=0;
                        for(int row=0;row<Size;row++)
                            {
                                for(int col=0;col<Size;col++)
                                    {
                                         int i_ind=i-Size/2+row;
                                         int j_ind=j-Size/2+col;
                                         if(!valid_indices(i_ind,j_ind))
                                         {
                                         R_sum+=pix[i][j][0]*kernel[row][col];
                                         G_sum+=pix[i][j][1]*kernel[row][col];
                                         B_sum+=pix[i][j][2]*kernel[row][col];
                                         }
                                         else{
                                         R_sum+=pix[i_ind][j_ind][0]*kernel[row][col];
                                         G_sum+=pix[i_ind][j_ind][1]*kernel[row][col];
                                         B_sum+=pix[i_ind][j_ind][2]*kernel[row][col];
                                         } 
                                    }
                            }
                                         R_sum/=mult;
                                         G_sum/=mult;
                                         B_sum/=mult;
                                         New_pix[i][j][0]=calibration(R_sum);
                                         New_pix[i][j][1]=calibration(G_sum);
                                         New_pix[i][j][2]=calibration(B_sum);
                    }
            }
       copy_matrix(New_pix);
     }
    void image::multipication(float**matrix)
     {
       unsigned char***New_pix=create_matrix();
        for(int i=0;i<height;i++)
            {
                for(int j=0;j<width;j++)
                    { float rsum=0,gsum=0,bsum=0;
                        for(int k=0;k<width;k++)
                          {
                            rsum+=pix[i][k][0]*matrix[k][j];
                            gsum+=pix[i][k][1]*matrix[k][j];
                            bsum+=pix[i][k][2]*matrix[k][j];
                          }
                     New_pix[i][j][0]=calibration(static_cast<int>(rsum));
                     New_pix[i][j][1]=calibration(static_cast<int>(gsum));
                     New_pix[i][j][2]=calibration(static_cast<int>(bsum));
                    }
            }
       copy_matrix(New_pix);
     }
