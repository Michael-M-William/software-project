#pragma once
#include "image.h"
#include "helper.h"
#include "cmodel_changer.h"
 class cmodel_editor
 {
 private:
 //tool boxs
    help h;
    cmodel_changer cmc;    
//dara             
    image *og_img;                      //pointer for the real image && in the end:: if save og=tem ||esle dont chanf
    image *temp_img;                    //image that is desplayed  all edits on it
    unsigned char *ch0 ,*ch1,*ch2;      //desplay for every chanel
    unsigned char og_state;             //at the end og image should be in this state
    int pix_num;
//func
 public:
    cmodel_editor(image&ii, unsigned char desired_state);


    ~cmodel_editor();

    //مش عارف اعملهم ازاي
    void show_ch0();
    void show_ch1();
    void show_ch2();

    void edit_ch0(int beta);
    void edit_ch1(int beta);
    void edit_ch2(int beta);

    void save_edit();
    void cancel_edit();



 };



