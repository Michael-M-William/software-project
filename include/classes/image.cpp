#define STB_IMAGE_IMPLEMENTATION
#include <iostream>
#include "stb_image.h"
#include "image.h"
using namespace std;
////////////////////////////////////////////////////////////constructors//////////////////////////////////////////////////

void check_image(unsigned char* img)
{
    if (img == NULL) cout << "Error in loading the image!" << endl;
    else             cout << "Image loaded successfully!" << endl;

}

image::image(char* URL)
{
    img = stbi_load(URL, &width, &height, &channels, 4);
     check_image(img);
}
image::image()
{
    char URL[100000000];
    cin>>URL;
       img = stbi_load(URL, &width, &height, &channels, 4) ;
       check_image(img);
       
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
