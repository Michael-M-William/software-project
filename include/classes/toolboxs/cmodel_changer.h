#pragma once
#include "image.h"
using namespace std;
enum {RGB=0,YUV=1,HSV=2,OKLCH=3,LAB=4};
class image;
class cmodel_changer
{
    //show
    //    void show_rgb(image*);
    //    void show_YUV(image*);
    //    void show_HSV(image*);
    //    void show_CMYK(image*);
    //    void show_OKLCH(image*);
    //    void show_HEX(image*);
    //
    //void change_channel_value(unsigned char ***&y, int height,int width,int ch,int beta);

    // RGB
        public:
        void convert_to_model(image*,int state_desired_state);  

    private:
        void convert_to_RGB(image*);

            void YUV_to_RGB(image*);
            void HSV_to_RGB(image*);
            void CMYK_to_RGB(image*);
            void OKLCH_to_RGB(image*);
            void LAB_to_RGB(image*);



            void RGB_to_YUV(image*);
            void RGB_to_HSV(image*);
            void RGB_to_CMYK(image*);
            void RGB_to_OKLCH(image*);
            void RGB_to_LAB(image*);

    

};
//color_models o;
//image i;
//o.convert_to_RGB(this);