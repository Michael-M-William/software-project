#include "texture.h"
#include <GLFW/glfw3.h>
#include "stb_image.h"      // من غير #define، التعريف موجود في image.cpp

bool load_texture(const char* path, Texture& out) { //! Add it to image class 
    int w, h, ch;  //!delete
    unsigned char* data = stbi_load(path, &w, &h, &ch, 4);//!delete   // 4 = RGBA
    if (!data) return false;//!delete
    //unsigned char* i;
    // conv_to_1d(pix,i,w,h,ch);

    if (out.id) glDeleteTextures(1, &out.id);                // امسح الصورة القديمة
    glGenTextures(1, &out.id);
    glBindTexture(GL_TEXTURE_2D, out.id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    out.w = w;
    out.h = h;
    return true;
}