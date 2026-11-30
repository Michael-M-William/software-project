#pragma once
using namespace std;
enum {R=0,G,B};
enum {Y=0,U,V};
enum {RGB=0,YUV,HSV,CMYK,OKLCH,HEX};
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
        void convert_to_YUV(image*);
        void convert_to_HSV(image*);
        void convert_to_CMYK(image*);
        void convert_to_OKLCH(image*);
        void convert_to_HEX(image*);


            void YUV_to_RBG(image*);
            void HSV_to_RBG(image*);
            void CMYK_to_RBG(image*);
            void OKLCH_to_RBG(image*);
            void HEX_to_RBG(image*);

    // YUV  
        
            void RGB_to_YUV(image*);
            void HSV_to_YUV(image*);
            void CMYK_to_YUV(image*);
            void OKLCH_to_YUV(image*);
            void HEX_to_YUV(image*);

    // HSV  

            void RGB_to_HSV(image*);
            void YUV_to_HSV(image*);
            void CMYK_to_HSV(image*);
            void OKLCH_to_HSV(image*);
            void HEX_to_HSV(image*);
    // CMYK 
            void RGB_to_CMYK(image*);
            void HSV_to_CMYK(image*);
            void YUV_to_CMYK(image*);
            void OKLCH_to_CMYK(image*);
            void HEX_to_CMYK(image*);
    //OKLCH

            void RGB_to_OKLCH(image*);
            void HSV_to_OKLCH(image*);
            void CMYK_to_OKLCH(image*);
            void YUV_to_OKLCH(image*);
            void HEX_to_OKLCH(image*);
    // HEX  

            void RGB_to_HEX(image*);
            void HSV_to_HEX(image*);
            void CMYK_to_HEX(image*);
            void OKLCH_to_HEX(image*);
            void YUV_to_HEX(image*);
    

};
//color_models o;
//image i;
//o.convert_to_RGB(this);