#include <iostream>
#include <algorithm>
#include "cmodel_editor.h"
using namespace std;

    cmodel_editor::cmodel_editor(image&ii, unsigned char desired_state)
     {

        og_img=&ii;
        desir_state=desired_state;
        og_state=og_img->color_state;
        width=ii.get_width();
        height=ii.get_height();
        channels=4;

        pix_num= height * width *4;

    temp_img=new unsigned char[pix_num];
    og_img_og_state=new unsigned char[pix_num];
    og_img_dsir_state=new unsigned char[pix_num];
    ch0 =new unsigned char[pix_num];
    ch1 =new unsigned char[pix_num];
    ch2 =new unsigned char[pix_num];

    for(int i=0;i<pix_num;i++) {temp_img[i]=og_img->current_state[i];   og_img_og_state[i]=og_img->current_state[i];}

    cmc.convert_to_model(og_img,desired_state);

    for(int i=0;i<pix_num;i++)og_img_dsir_state[i]=og_img->current_state[i];

    for(int i=0;i<pix_num;i++)
    {
        //temp_img[i]=og_img->current_state[i];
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
        delete[]og_img_dsir_state;
        og_img->color_state = og_state;
        og_img->pix_from_state();
        delete[](og_img->current_state);
        og_img->current_state=temp_img;
        //~this;
    }
    void cmodel_editor:: cancel_edit()
    {
        delete[]temp_img;
        delete[](og_img->current_state);
        og_img->current_state=og_img_dsir_state;
        og_img->color_state = desir_state;   // og_img_dsir_state is in the desired model
        //~this;
    }


 
    
 cmodel_editor::~cmodel_editor()
 {
    //do save or cancel
    cmc.convert_to_model(og_img,og_state);
    delete[]ch0;
    delete[]ch1;
    delete[]ch2;
    delete[]og_img_og_state;
    //delete[]temp_img;
                                                //exit sub window
 }
 

 void cmodel_editor::edit_ch0(int beta)
 {
    for(int i=0;i<pix_num;i+=4)
        ch0[i] = static_cast<unsigned char>(std::clamp(og_img_dsir_state[i] + beta, 0, 255));

    // build the image from the three stored channels (each ch has its channel, the rest are 0)
    for(int i=0;i<pix_num;i++)
        og_img->current_state[i] = (i%4==3) ? og_img_dsir_state[i] : ch0[i]+ch1[i]+ch2[i];

    og_img->color_state = desir_state;        // this data is in the desired model
    cmc.convert_to_model(og_img,og_state);    // back to the original model
    copy_to_temp();                           // all three channels
 }

 void cmodel_editor::edit_ch1(int beta)
 {
    for(int i=1;i<pix_num;i+=4)
        ch1[i] = static_cast<unsigned char>(std::clamp(og_img_dsir_state[i] + beta, 0, 255));

    // build the image from the three stored channels (each ch has its channel, the rest are 0)
    for(int i=0;i<pix_num;i++)
        og_img->current_state[i] = (i%4==3) ? og_img_dsir_state[i] : ch0[i]+ch1[i]+ch2[i];

    og_img->color_state = desir_state;        // this data is in the desired model
    cmc.convert_to_model(og_img,og_state);    // back to the original model
    copy_to_temp();                           // all three channels
 }

 void cmodel_editor::edit_ch2(int beta)
 {
    for(int i=2;i<pix_num;i+=4)
        ch2[i] = static_cast<unsigned char>(std::clamp(og_img_dsir_state[i] + beta, 0, 255));

    // build the image from the three stored channels (each ch has its channel, the rest are 0)
    for(int i=0;i<pix_num;i++)
        og_img->current_state[i] = (i%4==3) ? og_img_dsir_state[i] : ch0[i]+ch1[i]+ch2[i];

    og_img->color_state = desir_state;        // this data is in the desired model
    cmc.convert_to_model(og_img,og_state);    // back to the original model
    copy_to_temp();                           // all three channels
 }

 void cmodel_editor::copy_to_temp()
 {
    for(int i=0;i<pix_num;i++)
        if(i%4!=3) temp_img[i]=og_img->current_state[i];
 }
