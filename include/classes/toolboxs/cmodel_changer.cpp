#include <iostream>
#include <cmath>
#include <algorithm>
#include "image.h"
#include "cmodel_changer.h"
using namespace std;

namespace
{
    const double PI = 3.14159265358979323846;

    inline unsigned char clamp_byte(double v)           // round + clamp to 0..255
    {
        v += 0.5;
        return (unsigned char)(v < 0 ? 0 : (v > 255 ? 255 : v));
    }
    inline double clamp01(double v) { return v < 0 ? 0 : (v > 1 ? 1 : v); }

    inline double srgb_to_linear(double c)
    {
        return c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4);
    }
    inline double linear_to_srgb(double c)
    {
        c = clamp01(c);
        return c <= 0.0031308 ? c * 12.92 : 1.055 * pow(c, 1.0 / 2.4) - 0.055;
    }



    // CIE Lab helper functions (D65 white point)
    const double XN = 0.95047, YN = 1.0, ZN = 1.08883;
    const double LAB_EPS = 216.0 / 24389.0;          // (6/29)^3
    const double LAB_K   = 841.0 / 108.0;            // 1 / (3 * (6/29)^2)

    inline double lab_f(double t)
    {
        return t > LAB_EPS ? cbrt(t) : LAB_K * t + 4.0 / 29.0;
    }
    inline double lab_finv(double t)
    {
        double t3 = t * t * t;
        return t3 > LAB_EPS ? t3 : (t - 4.0 / 29.0) / LAB_K;
    }



}

void cmodel_changer::convert_to_model(image *i, int desired_state)
{
    //cout<<"1"<<endl;
    if (desired_state == i->color_state) return;
    //cout<<"2"<<endl;
    i->conv_1d_3d();
    convert_to_RGB(i);                     // sets color_state = RGB
    
    //  cout<<"5"<<endl;
    //for(int x=0;x<5;x++)cout<<int(i->img[x])<<"  ";
    //cout<<"desired_state: "<<desired_state<<endl;
    //cout<<endl;

    if (desired_state == YUV)   RGB_to_YUV(i);
    //cout<<"8"<<endl;
    if (desired_state == HSV)   RGB_to_HSV(i);
    if (desired_state == OKLCH) RGB_to_OKLCH(i);
    if (desired_state == LAB)   RGB_to_LAB(i);
    i->color_state = desired_state;         // the RGB_to_X functions don't set it
    i->conv_to_1d();
   // for(int x=0;x<5;x++)cout<<int(i->current_state[x])<<"  ";
}

void cmodel_changer::convert_to_RGB(image *i)
{
        //cout<<"4"<<endl;
    if      (i->color_state == RGB)   {    cout<<"it is alredy RGB"<<endl;return;}
    else if (i->color_state == YUV)   YUV_to_RGB(i);
    else if (i->color_state == HSV)   HSV_to_RGB(i);
    else if (i->color_state == OKLCH) OKLCH_to_RGB(i);
    else if (i->color_state == LAB)   LAB_to_RGB(i);
    i->color_state = RGB;
    i->conv_to_1d();
}

////////////////////////////////////////////////// from RGB //////////////////////////////////////////////////

void cmodel_changer::RGB_to_YUV(image *ii)
{
    //cout<<"6"<<endl;
    unsigned char ***pix = ii->pix;
    for (int i = 0; i < ii->height; i++)
        for (int j = 0; j < ii->width; j++)
        {
            double r = pix[i][j][R], g = pix[i][j][G], b = pix[i][j][B];
            double y =  0.257 * r + 0.504 * g + 0.098 * b + 16;
            double u = -0.148 * r - 0.291 * g + 0.439 * b + 128;
            double v =  0.439 * r - 0.368 * g - 0.071 * b + 128;
            pix[i][j][Y] = clamp_byte(y);
            pix[i][j][U] = clamp_byte(u);
            pix[i][j][V] = clamp_byte(v);
        }
        ii->conv_to_1d();
        //cout<<"7"<<endl;
        //for(int x=0;x<5;x++)cout<<int(ii->current_state[x])<<"  ";
        //cout<<endl;

}

void cmodel_changer::RGB_to_HSV(image *ii)
{
    unsigned char ***pix = ii->pix;
    for (int i = 0; i < ii->height; i++)
        for (int j = 0; j < ii->width; j++)
        {
            double r = pix[i][j][R] / 255.0;
            double g = pix[i][j][G] / 255.0;
            double b = pix[i][j][B] / 255.0;

            double mx = max(r, max(g, b)), mn = min(r, min(g, b));
            double d = mx - mn, h = 0;

            if (d > 1e-12)
            {
                if      (mx == r) h = 60.0 * fmod((g - b) / d, 6.0);
                else if (mx == g) h = 60.0 * ((b - r) / d + 2.0);
                else              h = 60.0 * ((r - g) / d + 4.0);
                if (h < 0) h += 360.0;
            }
            double s = (mx <= 1e-12) ? 0 : d / mx;

            pix[i][j][0] = clamp_byte(h / 360.0 * 255.0);   // H
            pix[i][j][1] = clamp_byte(s * 255.0);           // S
            pix[i][j][2] = clamp_byte(mx * 255.0);          // V
        }
}

void cmodel_changer::RGB_to_OKLCH(image *ii)
{
    unsigned char ***pix = ii->pix;
    for (int i = 0; i < ii->height; i++)
        for (int j = 0; j < ii->width; j++)
        {
            double lr = srgb_to_linear(pix[i][j][R] / 255.0);
            double lg = srgb_to_linear(pix[i][j][G] / 255.0);
            double lb = srgb_to_linear(pix[i][j][B] / 255.0);

            double l = cbrt(0.4122214708 * lr + 0.5363325363 * lg + 0.0514459929 * lb);
            double m = cbrt(0.2119034982 * lr + 0.6806995451 * lg + 0.1073969566 * lb);
            double s = cbrt(0.0883024619 * lr + 0.2817188376 * lg + 0.6299787005 * lb);

            double L = 0.2104542553 * l + 0.7936177850 * m - 0.0040720468 * s;
            double a = 1.9779984951 * l - 2.4285922050 * m + 0.4505937099 * s;
            double b = 0.0259040371 * l + 0.7827717662 * m - 0.8086757660 * s;

            double C = sqrt(a * a + b * b);
            double h = atan2(b, a);
            if (h < 0) h += 2.0 * PI;

            pix[i][j][0] = clamp_byte(L * 255.0);               // L: 0..1
            pix[i][j][1] = clamp_byte(C / 0.4 * 255.0);         // C: 0..0.4
            pix[i][j][2] = clamp_byte(h / (2.0 * PI) * 255.0);  // h: 0..2pi
        }
}

////////////////////////////////////////////////// to RGB //////////////////////////////////////////////////

void cmodel_changer::YUV_to_RGB(image *ii)
{
    unsigned char ***pix = ii->pix;
    for (int i = 0; i < ii->height; i++)
        for (int j = 0; j < ii->width; j++)
        {
            double c = pix[i][j][Y] - 16.0;
            double d = pix[i][j][U] - 128.0;
            double e = pix[i][j][V] - 128.0;
            pix[i][j][R] = clamp_byte(1.164 * c            + 1.596 * e);
            pix[i][j][G] = clamp_byte(1.164 * c - 0.392 * d - 0.813 * e);
            pix[i][j][B] = clamp_byte(1.164 * c + 2.018 * d);
        }
}

void cmodel_changer::HSV_to_RGB(image *ii)
{
    unsigned char ***pix = ii->pix;
    for (int i = 0; i < ii->height; i++)
        for (int j = 0; j < ii->width; j++)
        {
            double h = pix[i][j][0] / 255.0 * 360.0;
            double s = pix[i][j][1] / 255.0;
            double v = pix[i][j][2] / 255.0;

            double c  = v * s;
            double hp = fmod(h, 360.0) / 60.0;
            double x  = c * (1 - fabs(fmod(hp, 2.0) - 1));
            double r = 0, g = 0, b = 0;

            if      (hp < 1) { r = c; g = x; }
            else if (hp < 2) { r = x; g = c; }
            else if (hp < 3) { g = c; b = x; }
            else if (hp < 4) { g = x; b = c; }
            else if (hp < 5) { r = x; b = c; }
            else             { r = c; b = x; }

            double m = v - c;
            pix[i][j][R] = clamp_byte((r + m) * 255.0);
            pix[i][j][G] = clamp_byte((g + m) * 255.0);
            pix[i][j][B] = clamp_byte((b + m) * 255.0);
        }
}

void cmodel_changer::OKLCH_to_RGB(image *ii)
{
    unsigned char ***pix = ii->pix;
    for (int i = 0; i < ii->height; i++)
        for (int j = 0; j < ii->width; j++)
        {
            double L = pix[i][j][0] / 255.0;
            double C = pix[i][j][1] / 255.0 * 0.4;
            double h = pix[i][j][2] / 255.0 * 2.0 * PI;
            double a = C * cos(h), b = C * sin(h);

            double l = L + 0.3963377774 * a + 0.2158037573 * b;
            double m = L - 0.1055613458 * a - 0.0638541728 * b;
            double s = L - 0.0894841775 * a - 1.2914855480 * b;
            l = l * l * l;  m = m * m * m;  s = s * s * s;

            double lr = +4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s;
            double lg = -1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s;
            double lb = -0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s;

            pix[i][j][R] = clamp_byte(linear_to_srgb(lr) * 255.0);
            pix[i][j][G] = clamp_byte(linear_to_srgb(lg) * 255.0);
            pix[i][j][B] = clamp_byte(linear_to_srgb(lb) * 255.0);
        }
}

        void cmodel_changer::RGB_to_LAB(image *ii)
{
    unsigned char ***pix = ii->pix;
    for (int i = 0; i < ii->height; i++)
        for (int j = 0; j < ii->width; j++)
        {
            // 1. sRGB -> linear light
            double r = srgb_to_linear(pix[i][j][R] / 255.0);
            double g = srgb_to_linear(pix[i][j][G] / 255.0);
            double b = srgb_to_linear(pix[i][j][B] / 255.0);

            // 2. linear RGB -> XYZ (D65)
            double X = 0.4124564 * r + 0.3575761 * g + 0.1804375 * b;
            double Y = 0.2126729 * r + 0.7151522 * g + 0.0721750 * b;
            double Z = 0.0193339 * r + 0.1191920 * g + 0.9503041 * b;

            // 3. XYZ -> Lab
            double fx = lab_f(X / XN);
            double fy = lab_f(Y / YN);
            double fz = lab_f(Z / ZN);

            double L  = 116.0 * fy - 16.0;      // 0..100
            double a  = 500.0 * (fx - fy);      // about -86..+98 for sRGB
            double bb = 200.0 * (fy - fz);      // about -108..+94 for sRGB

            // 4. store as bytes
            pix[i][j][0] = clamp_byte(L * 255.0 / 100.0);   // L: 0..100 -> 0..255
            pix[i][j][1] = clamp_byte(a + 128.0);           // a: offset by 128
            pix[i][j][2] = clamp_byte(bb + 128.0);          // b: offset by 128
        }
}

void cmodel_changer::LAB_to_RGB(image *ii)
{
    unsigned char ***pix = ii->pix;
    for (int i = 0; i < ii->height; i++)
        for (int j = 0; j < ii->width; j++)
        {
            double L = pix[i][j][0] * 100.0 / 255.0;
            double a = pix[i][j][1] - 128.0;
            double b = pix[i][j][2] - 128.0;

            // Lab -> XYZ
            double fy = (L + 16.0) / 116.0;
            double fx = fy + a / 500.0;
            double fz = fy - b / 200.0;

            double X = XN * lab_finv(fx);
            double Y = YN * lab_finv(fy);
            double Z = ZN * lab_finv(fz);

            // XYZ -> linear RGB
            double lr =  3.2404542 * X - 1.5371385 * Y - 0.4985314 * Z;
            double lg = -0.9692660 * X + 1.8760108 * Y + 0.0415560 * Z;
            double lb =  0.0556434 * X - 0.2040259 * Y + 1.0572252 * Z;

            // linear -> sRGB bytes
            pix[i][j][R] = clamp_byte(linear_to_srgb(lr) * 255.0);
            pix[i][j][G] = clamp_byte(linear_to_srgb(lg) * 255.0);
            pix[i][j][B] = clamp_byte(linear_to_srgb(lb) * 255.0);
        }
}



