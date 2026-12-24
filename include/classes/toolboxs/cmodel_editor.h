// cmodel_editor.h (matches the user's cmodel_editor.cpp)
#pragma once
#include "image.h"
#include "cmodel_changer.h"

class cmodel_editor
{
private:
    cmodel_changer cmc;
    image* og_img;                  // image being edited
    unsigned char* og_img_og_state;   // pixels before conversion
    unsigned char* og_img_dsir_state; // pixels after conversion (slider base)
    unsigned char og_state;         // color model to return to
    unsigned char desir_state;      // color model being edited
    int pix_num;                    // number of bytes (width * height * 4)
    void copy_to_temp();            // copies the 3 color channels to temp_img


public:
    unsigned char* temp_img;            // result of the edits
    unsigned char *ch0, *ch1, *ch2;     // one isolated channel each
    int width = 0;
    int height = 0;
    int channels = 0;

    cmodel_editor(image& ii, unsigned char desired_state);
    ~cmodel_editor();

    void edit_ch0(int beta);
    void edit_ch1(int beta);
    void edit_ch2(int beta);

    void save_edit();
    void cancel_edit();
};
