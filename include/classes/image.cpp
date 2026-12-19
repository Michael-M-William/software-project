#include "stb_image.h"
#include "texture.h"
#include <iostream>
#include <GLFW/glfw3.h>
#include "image.h"
#include "history.h"
#include <cmath>
#include<cstring>
using namespace std;
/////////////////////////////////////////////////support funs///////////////////////////////
//check the impont
bool check_image(unsigned char* img)
{
    if (img == NULL) {cout << "Error in loading the image!" << endl;return 1;}
    else             {cout << "Image loaded successfully!" << endl;return 0;}

}
/////////////////////////////////////////////////pixel handeling///////////////////////////////////

// make pixel materix
void image::construct_pix()
{
    int i=0,j=0,k=0;
    pix=new unsigned char** [height];
    for(i=0;i<height;i++){
        pix[i]=new unsigned char* [width];
        for(j=0;j<width;j++){
            pix[i][j]=new unsigned char [channels]; 
        }     
    }
}

//fill pix
void image::conv_1d_3d()
{
    int i=0,j=0,k=0;
    for(i=0;i<height;i++)
        for(j=0;j<width;j++)
            for(k=0;k<channels;k++)
                pix[i][j][k]=current_state[k+(j*channels)+(i*width*channels)];//fill
}

//refill img
void image::conv_to_1d()//over wrire over img
{
    if(color_state!=RGB)convert_to_RGB();
    //img=new unsigned char [total];
   // current_state = new unsigned char[height*width*channels];
   delete[] current_state;
   current_state = new unsigned char[height*width*channels];
    int i=0,j=0,k=0;
    for(i=0;i<height;i++)    
        for(j=0;j<width;j++)
            for(k=0;k<channels;k++)
            { 
                current_state[k+(j*channels)+(i*width*channels)]=pix[i][j][k];//fill
                //int index=k+(j*channels)+(i*width*channels);
                //current_state[index]=pix[i][j][k];//fill
                // img[index] = pix[i][j][k];  //! سبب مشكلة عدم تحديث بعد الفلتر
            }
}
 
//////////////////////////////////////////////////////////constructors//////////////////////////////////////////////////
image::image(image* iii)
{
    copy_URL(iii->URL);
    channels=4;        //! مشكلة لازم اجبرها انها تبقى 4  بتعملي
    height =iii->height;
    original_height=iii->height;
    width = iii->width;
    original_width=iii->width;
    total=height*width*channels;


    img = new unsigned char [total];
    current_state = new unsigned char [total];
    Slider = new unsigned char [total];

    for(long long i=0  ; i< total ; i++)
    {
        img[i]=iii->img[i];
        current_state[i] = img[i]; 
    }

    if (pix==NULL)construct_pix();
    conv_1d_3d();

        // مش متاكد من حاجه بعد كده
        //contne 3bsabor
    int big = max(height,width);
    mask = new unsigned char[big*big*4];   //must be 4 not channels , it always use transparency
    for(int i = 0 ; i < big*big ; i++)  // mask is initially transparent and has green color
    {
        mask[i*channels] = 0;
        mask[i*channels +1] = 255;        
        mask[i*channels + 2] = 0;
        mask[i*channels +3] = 0;
    }
    pixel_is_selected = new bool*[big];
    for(int i = 0 ; i < big ; i++)
     { 
        pixel_is_selected[i] = new bool[big];
     }
    
    set_selection();
}

image::image(int l,int w)//:URL(url)                       //will it copy right //prob1
{
    if(URL!="brush")copy_URL("brush");                          //solve the 2 problems
    channels=4;        //! مشكلة لازم اجبرها انها تبقى 4  بتعملي
    height =l;
    original_height=l;
    width = w;
    original_width=w;
    total=height*width*channels;
    //test;
    history = new History();

    img = new unsigned char [total];
    current_state = new unsigned char [total];
    Slider = new unsigned char [total];

    for(long long i=0  ; i< l*w ; i++)
    {
        img[i*channels] = 255;         ///R
        img[i*channels +1] = 255;    //G    
        img[i*channels + 2] = 255;     //B
        img[i*channels +3] = 0;      //T
    }

    for(long long i=0  ; i< total ; i++)
    {current_state[i] = img[i]; }

    if (pix==NULL)construct_pix();
    conv_1d_3d();
    //delete[]img;

    //3bSabour
    int big = max(l,w);
    pixel_is_selected = new bool*[big];
    for(int i = 0 ; i < big ; i++)
     { pixel_is_selected[i] = new bool[big];}
    for(int i = 0 ; i < big ; i++)
        for(int j = 0 ; j < big ; j++)
            pixel_is_selected[i][j] = 1;
    
    mask = new unsigned char[big*big*4];   //must be 4 not channels , it always use transparency
    for(int i = 0 ; i < big*big ; i++)  // mask is initially transparent and has green color
    {
        mask[i*channels] = 0;
        mask[i*channels +1] = 0;        
        mask[i*channels + 2] = 100;
        mask[i*channels +3] = 0;
    }
    //set_selection();
    //mask_is_on = false;

}


image::image(const char* url)//:URL(url)                       //will it copy right //prob1
{
    if(URL!=url)copy_URL(url);                          //solve the 2 problems
    img = stbi_load(URL, &original_width, &original_height, &channels, 4);
    bool test;
    test=check_image(img);
    if (test==1)return;
     channels=4;        //! مشكلة لازم اجبرها انها تبقى 4  بتعملي
    
    height = original_height;
    width = original_width;
    total=height*width*channels;

    current_state = new unsigned char [total];
    Slider = new unsigned char [total];
    for(long long i=0  ; i< total ; i++)
    {current_state[i] = img[i]; }

    if (pix==NULL)construct_pix();
    conv_1d_3d();
    //delete[]img;

    //3bSabour
    int big = max(height,width);
    mask = new unsigned char[big*big*4];   //must be 4 not channels , it always use transparency
    for(int i = 0 ; i < big*big ; i++)  // mask is initially transparent and has green color
    {
        mask[i*channels] = 0;
        mask[i*channels +1] = 255;        
        mask[i*channels + 2] = 0;
        mask[i*channels +3] = 0;
    }
    pixel_is_selected = new bool*[big];
    for(int i = 0 ; i < big ; i++)
     { 
        pixel_is_selected[i] = new bool[big];
     }

     history = new History();
     edit_type = Was_Filter;
    set_selection();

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

    remove_changes();
    
    image(URL);                                         //not most effichent :it will copy itself to itself//prob2
    return;
}


image::~image()
{
    delete[]URL;
    delete[]img;
    delete[]current_state;
    delete[] Slider;
    history->clear_history();
    delete history;
    hlp.delete_3d_arr(pix,height,width,channels);
    hlp.delete_2d_arr(pixel_is_selected,height,width);
    delete[] mask;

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

void image::copy_URL(const char* url)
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

void image::info()
{
    cout<<"height: "<<height<<"\twidth: "<<width<<"\tchannels:"<<channels<<"\ttotal:"<<total;
    cout<<"\ncolor state: "<<color_state ;
}


bool image::to_texture(Texture& out) const
{
    if (pix == nullptr) return false;       // مفيش صورة متحملة



    if (!out.id) glGenTextures(1, &out.id); // لو فيه texture قديم نستخدم نفس الرقم ونكتب فوقه (من غير تسريب)
    glBindTexture(GL_TEXTURE_2D, out.id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, current_state);
    //glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, current_state);


    out.w = width;
    out.h = height;
    return true;
}

bool image::to_texture(Texture& out,bool user) const
{
    if (pix == nullptr) return false;       // مفيش صورة متحملة

    unsigned char* shown_on_screen = paint_layer; 
    if(user == sabour)
    {
        shown_on_screen = mask;
    }

    if (!out.id) glGenTextures(1, &out.id); // لو فيه texture قديم نستخدم نفس الرقم ونكتب فوقه (من غير تسريب)
    glBindTexture(GL_TEXTURE_2D, out.id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, shown_on_screen);
    //glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, current_state);

    out.w = width;
    out.h = height;
    return true;
}

bool image::update_texture(Texture& out ) const
{
    glBindTexture(GL_TEXTURE_2D, out.id);

glTexSubImage2D(
                GL_TEXTURE_2D,
                0,
                0, 0,
                width,
                height,
                GL_RGBA,
                GL_UNSIGNED_BYTE,
                current_state
            );
return true;
}

bool image::update_texture(Texture& out , bool user  ) const
{
    glBindTexture(GL_TEXTURE_2D, out.id);
    unsigned char* on_screen = paint_layer;
    if(user == sabour)
    {
        on_screen = mask;
    }
glTexSubImage2D(
                GL_TEXTURE_2D,
                0,
                0, 0,
                width,
                height,
                GL_RGBA,
                GL_UNSIGNED_BYTE,
                on_screen
            );
return true;
}


void image::Return_To_Oreginal_img()
{
         
    for(int i=0;i<total;i++)
       current_state[i]=img[i];
       conv_1d_3d();


}

//for brush
void image::change_pix(int l,int w,unsigned char rr,unsigned char gg,unsigned char bb,unsigned char alph)
{
    int a= (w*channels)+(l* width *channels);
    current_state[a]=rr;
    current_state[a+1]=gg;
    current_state[a+2]=bb;
    current_state[a+3]=alph;
}
void image::cpy_current_ForSlider(bool t)
 {    
          total=height*width*channels;
         if(!t)  //  Slider=current

       {  
             
        for(int i=0;i<total;i++)
           Slider[i]=current_state[i];
             
 
       }  
    else 
    {
      for(int i=0;i<total;i++)
          current_state[i]=Slider[i]; //  Current=Slider
            conv_1d_3d();
    }

}


double linearize(double c)
{
    c /= 255.0;

    return (c <= 0.04045)
        ? c / 12.92
        : pow((c + 0.055) / 1.055, 2.4);
}

double lab_f(double t)
{
    return (t > 0.008856)
        ? cbrt(t)
        : 7.787 * t + 16.0 / 116.0;
}

Lab image::RGB_to_Lab(unsigned char R,
               unsigned char G,
               unsigned char B)
{
    double r = linearize(R);
    double g = linearize(G);
    double b = linearize(B);

    double X = 0.4124564*r + 0.3575761*g + 0.1804375*b;
    double Y = 0.2126729*r + 0.7151522*g + 0.0721750*b;
    double Z = 0.0193339*r + 0.1191920*g + 0.9503041*b;

    double fx = lab_f(X / 0.95047);
    double fy = lab_f(Y / 1.00000);
    double fz = lab_f(Z / 1.08883);

    Lab result;

    result.L = 116.0 * fy - 16.0;
    result.a = 500.0 * (fx - fy);
    result.b = 200.0 * (fy - fz);

    return result;
}
 


//______________________returning pixels for Color Model Editor
 
unsigned char* image::get_pixels()
{
    return current_state;
}
 int image::get_width()
 {
     return width;
 }
  int::image::get_height()
  {
    return height;
  }

void image::set_from_rgba(const unsigned char* buf)
{
    // نكتب في current_state اللي بيتعرض ومنه بيتعمل to_texture
    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
        {
            const unsigned char* s = buf + (i * width + j) * 4;
            unsigned char* d = current_state + (i * width + j) * channels;
            for (int k = 0; k < channels; k++)
                d[k] = s[k];   // channels = 4 في الكلاس ده
        }

    conv_1d_3d();   // نزامن pix مع current_state عشان أي فلتر لاحق يشتغل صح
}

image* image::make_copy() const
{
    image* c = new image(height, width);   // الـ ctor بياخد (الارتفاع، العرض)
    c->color_state = color_state;
    memcpy(c->current_state, current_state, total);
    c->pix_from_state();
    return c;
}

void image::pix_from_state()
{
    conv_1d_3d();
}

void image::state_from_pix()
{
    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            for (int k = 0; k < channels; k++)
                current_state[k + (j * channels) + (i * width * channels)] = pix[i][j][k];
}