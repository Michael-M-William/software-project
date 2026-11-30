#include <iostream>
#include "image.h"
#include "cmodel_changer.h"
//منضيفش حاجه يادوب نكمل
using namespace std;
/*
    void cmodel_changer::change_channel_value(unsigned char ***&y, int height,int width,int ch,int beta)
    {
    //take channel id an increase it by beta ;
    for(int i=0;i<height;i++)
        {
            for(int j=0;j<width;j++)
                {
                    int NewValue=y[i][j][ch]+beta;
                    if(NewValue<0)NewValue=0;
                    if(NewValue>255)NewValue=255;
                    y[i][j][ch]=static_cast<unsigned char>(NewValue);
                }
        }
    }
    */
void cmodel_changer::convert_to_model(image *i,int desired_state)
{
    if(desired_state==RGB)convert_to_RGB(i);
    if(desired_state==YUV)convert_to_YUV(i);
    if(desired_state==HSV)convert_to_HSV(i);
    if(desired_state==CMYK)convert_to_CMYK(i);
    if(desired_state==OKLCH)convert_to_OKLCH(i);
    if(desired_state==_HEX)convert_to_HEX(i);


}


void cmodel_changer::convert_to_RGB(image*i )
{
    if(i->color_state==RGB)cout<<"it is alredy RGB"<<endl;
    else if(i->color_state==YUV)YUV_to_RBG(i);
    else if(i->color_state==HSV)HSV_to_RBG(i);

    i->color_state=RGB;
    return;
}

void cmodel_changer::convert_to_YUV(image* i)
{
    if(i->color_state==YUV)cout<<"it is alredy YUV"<<endl;
    else if(i->color_state==RGB)RGB_to_YUV(i);
    else if(i->color_state==HSV)HSV_to_YUV(i);
    i->color_state=YUV;
    return;
}
//////////////////////////////////////////////////////converters//////////////////////////////////

/////////to RGB
void cmodel_changer::YUV_to_RBG(image* ii)//not compleated
{
    unsigned char***pix=ii->pix;
    int i=0,j=0,k=0;
    for(i=0;i<ii->height;i++)
        for(j=0;j<ii->width;j++)
            for(k=0;k<ii->channels;k++)
            {
                // ALGORETHM
            }
                

}

/////////to YUV

void cmodel_changer::RGB_to_YUV(image* ii)
{
    unsigned char***pix=ii->pix;
    int y,u,v;
    int i=0,j=0,k=0;
    for(i=0;i<ii->height;i++)
        for(j=0;j<ii->width;j++)
        {
            y =  0.257 * pix[i][j][R] + 0.504 * pix[i][j][G] + 0.098 * pix[i][j][B] +  16;
            u = -0.148 * pix[i][j][R] - 0.291 * pix[i][j][G] + 0.439 * pix[i][j][B] + 128;
            v =  0.439 * pix[i][j][R] - 0.368 * pix[i][j][G] - 0.071 * pix[i][j][B] + 128;
            pix[i][j][Y]=y;
            pix[i][j][U]=u;
            pix[i][j][V]=v;
        }
                

}  