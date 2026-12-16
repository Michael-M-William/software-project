#include <iostream>
#include "cmodel_editor.h"
using namespace std;

    cmodel_editor::cmodel_editor(image&ii, unsigned char desired_state)
     {
        int width=ii.get_width();
        int height=ii.get_height();
        int channels=4;
        og_img=&ii;

    pix_num=(og_img->get_height()) * (og_img->get_width()) *4;
    temp_img=new unsigned char[pix_num];
    ch0 =new unsigned char[pix_num];
    ch1 =new unsigned char[pix_num];
    ch2 =new unsigned char[pix_num];

    og_state=og_img->color_state;
    cmc.convert_to_model(og_img,desired_state);

    for(int i=0;i<pix_num;i++)
    {
        temp_img[i]=og_img->current_state[i];
        if(i%4==0)
        {
            ch0[i]=og_img->current_state[i];
            ch1[i]=0;
            ch2[i]=0;
        }
        else if(i%4==1)
        {
            ch0[i]=0;
            ch1[i]=og_img->current_state[i];
            ch2[i]=0;
        }
        else if(i%4==2)
        {
            ch0[i]=0;
            ch1[i]=0;
            ch2[i]=og_img->current_state[i];
        }
        else
        {
            ch0[i]=255;
            ch1[i]=255;
            ch2[i]=255;
        }
    }

 }






    void cmodel_editor:: save_edit()
    {
       // og_img=temp_img;
        //~this;
    }
    void cancel_edit()
    {
        //~this;
    }


 
    
 cmodel_editor::~cmodel_editor()
 {
    //do save or cancel
    cmc.convert_to_model(og_img,og_state);
    delete[]ch0;
    delete[]ch1;
    delete[]ch2;
    delete[]temp_img;
                                                //exit sub window
 }
 

 void cmodel_editor::edit_ch0(int beta)
 {

    for(int i=0;i<pix_num;i+=4)
    {
        int NewValue =ch0[i] + beta;
        if(NewValue<0) NewValue=0;
        if(NewValue>255)NewValue=255;
        //temp_img->current_state[i]= static_cast<unsigned char> (NewValue);
        ch0[i]            = static_cast<unsigned char> (NewValue);
    }

    //update temp_img & ch0 desplay

 }

  void cmodel_editor::edit_ch1(int beta)
 {

    for(int i=1;i<pix_num;i+=4)
    {
        int NewValue =ch1[i]+beta;
        if(NewValue<0) NewValue=0;
        if(NewValue>255)NewValue=255;
        //temp_img->current_state[i]=static_cast<unsigned char>(NewValue);
        ch1[i]=static_cast<unsigned char>(NewValue);
    }
    //update temp_img & ch1 desplay
 }

   void cmodel_editor::edit_ch2(int beta)
 {

    for(int i=2;i<pix_num;i+=4)
    {
        int NewValue =ch2[i]+beta;
        if(NewValue<0) NewValue=0;
        if(NewValue>255)NewValue=255;
        //temp_img->current_state[i]=static_cast<unsigned char>(NewValue);
        ch2[i]=static_cast<unsigned char>(NewValue);
    }
    //update temp_img & ch1 desplay
 }