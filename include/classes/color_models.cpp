#include <iostream>
#include "image.h"

using namespace std;
///////////////////////////////////////////////////////base////////////////////////////////
void image::convert_to_RGB()
{
    if(color_state==RGB)cout<<"it is alredy RGB"<<endl;
    else if(color_state==YUV)YUV_to_RBG();
    // else if(color_state==HSV)HSV_to_RBG(); 
    
    color_state=RGB;
    return;
}
void image::convert_to_YUV()
{
    if(color_state==YUV)cout<<"it is alredy YUV"<<endl;
    else if(color_state==RGB)RGB_to_YUV();

    color_state=YUV;
    return;
}
//////////////////////////////////////////////////////converters//////////////////////////////////

/////////to RGB
void image::YUV_to_RBG()//not compleated
{
    int i=0,j=0,k=0;
    for(i=0;i<height;i++)
        for(j=0;j<width;j++)
            for(k=0;k<channels;k++)
            {
                // ALGORETHM
            }
                

}

/////////to YUV

void image::RGB_to_YUV()
{
    int y,u,v;
    int i=0,j=0,k=0;
    for(i=0;i<height;i++)
        for(j=0;j<width;j++)
        {
            y =  0.257 * pix[i][j][R] + 0.504 * pix[i][j][G] + 0.098 * pix[i][j][B] +  16;
            u = -0.148 * pix[i][j][R] - 0.291 * pix[i][j][G] + 0.439 * pix[i][j][B] + 128;
            v =  0.439 * pix[i][j][R] - 0.368 * pix[i][j][G] - 0.071 * pix[i][j][B] + 128;
            pix[i][j][Y]=y;
            pix[i][j][U]=u;
            pix[i][j][V]=v;
        }
                

}  
