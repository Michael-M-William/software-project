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
                              if(i==height-1||j==width-1)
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
    void image::convolution(unsigned char Size,signed char**kernel)
     {
       unsigned char***New_pix=create_matrix();
       for(int i=0;i<height;i++)
            {
                for(int j=0;j<width;j++)
                    {
                        short R_sum=0,G_sum=0,B_sum=0;
                        for(int row=0;row<Size;row++)
                            {
                                for(int col=0;col<Size;j++)
                                    {
                                         int i_ind=i-Size/2+row;
                                         int j_ind=j-Size/2+col;
                                         if(!is_valid(i_ind,j_ind))
                                         {
                                         R_sum+=pix[i][j][0];
                                         G_sum+=pix[i][j][1];
                                         B_sum+=pix[i][j][2];
                                         }
                                         else{
                                         R_sum+=pix[i_ind][j_ind][0];
                                         G_sum+=pix[i_ind][j_ind][1];
                                         B_sum+=pix[i_ind][j_ind][2];
                                         } 
                                    }
                            }
                                         New_pix[i][j][0]=R_sum;
                                         New_pix[i][j][1]=G_sum;
                                         New_pix[i][j][2]=B_sum;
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
                     New_pix[i][j][0]=static_cast<unsigned char>(rsum);
                     New_pix[i][j][1]=static_cast<unsigned char>(gsum);
                     New_pix[i][j][2]=static_cast<unsigned char>(bsum);
                    }
            }
       copy_matrix(New_pix);
     }
