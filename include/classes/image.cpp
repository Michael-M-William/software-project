#include "stb_image.h"
#include <iostream>

#include "image.h"
using namespace std;
/////////////////////////////////////////////////support funs///////////////////////////////
//check the impont
bool check_image(unsigned char* img)
{
    if (img == NULL) {cout << "Error in loading the image!" << endl;return 1;}
    else             {cout << "Image loaded successfully!" << endl;return 0;}

}

//make pixel materix
void conv_1d_3d(unsigned char*** pix,unsigned char* img,int w, int h,int ch=4)
{
    int i=0,j=0,k=0;
    pix=new unsigned char** [h];
    for(i=0;i<h;i++){
        pix[i]=new unsigned char* [w];
        for(j=0;j<w;j++){
            pix[i][j]=new unsigned char [ch];
            for(k=0;k<ch;k++){
                pix[i][j][k]=img[k+(j*ch)+(i*w*ch)];//fill
            }   
        }     
    }
}

void conv_to_1d(unsigned char*** pix,unsigned char* img,int w, int h,int ch=4)
{
    img=new unsigned char [w*h*ch];

    int i=0,j=0,k=0;
    pix=new unsigned char** [h];
    for(i=0;i<h;i++){
        pix[i]=new unsigned char* [w];
        for(j=0;j<w;j++){
            pix[i][j]=new unsigned char [ch];
            for(k=0;k<ch;k++){
                img[k+(j*ch)+(i*w*ch)]=pix[i][j][k];//fill
            }   
        }     
    }
}
 
//////////////////////////////////////////////////////////constructors//////////////////////////////////////////////////

image::image(char* url)//:URL(url)                       //will it copy right //prob1
{
    if(URL!=url)copy_URL(url);                          //solve the 2 problems
    img = stbi_load(URL, &width, &height, &channels, 4);
    bool test;
    test=check_image(img);
    if (test==1)return;

    conv_1d_3d(pix, img ,width, height, channels);
    delete[]img;

}

image::image()
{
    //check
    if(URL==NULL) get_URL();

    image(URL);                                          //not most effichent :it will copy itself to itself //prob2
}

void image::change_image()
{
    //check
    bool t;
    t=change_URL();
    if (t==0){cout<<"error loading image"<<endl;return ;}

    image(URL);                                         //not most effichent :it will copy itself to itself//prob2
    return;
}

///////////////////////////////////////////////////private fun/////////////////////////////////////////////////

bool image::change_URL()
{
    //check URL
    if(URL==NULL){cout<<"there is not URL to change"<<endl;return 0;}
    delete[]URL;

    get_URL();
    return 1;

}

void image::get_URL()
{
    //geting input
    char url[100000];
    cin>>url;

    copy_URL(url);
    return;
}

void image::copy_URL(char url[])
{
    //count the lenth
    int i=0;
    while(url[i++]);

    //copy
    URL=new char[i];
    i=0;
    URL[0]=url[0];
    while(url[i++])URL[i]=url[i];

    return;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
