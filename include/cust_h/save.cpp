#include "ui.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include "stb_image_write.h" 
#include "ui_state.h"

void save_image_1d(const char* filename, int width, int height, int channels, const unsigned char* data, int save_type=png) {
    if (!filename || filename[0] == '\0' || !data || width <= 0 || height <= 0) return;

    int success = 0;
    if (save_type == jpg || save_type == jpeg) {
        success = stbi_write_jpg(filename, width, height, channels, data, 95);
    } else if (save_type == bmp) {
        success = stbi_write_bmp(filename, width, height, channels, data);
    } else {
        success = stbi_write_png(filename, width, height, channels, data, width * channels);
    }

    if (!success) {
        std::cerr << "Failed to save image: " << filename << "\n";
        return;
    }
    std::cout << "Image saved successfully: " << filename << "\n";
}



