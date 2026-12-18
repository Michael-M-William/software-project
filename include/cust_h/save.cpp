#include "ui.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include "stb_image_write.h"

void save_image_1d(const char* filename, int width, int height, int channels, const unsigned char* data) {
    if (!filename || filename[0] == '\0' || !data || width <= 0 || height <= 0) return;

    std::string path(filename);
    std::string ext;
    size_t dot = path.find_last_of('.');
    if (dot != std::string::npos) {
        ext = path.substr(dot + 1);
        std::transform(ext.begin(), ext.end(), ext.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    }

    int success = 0;
    if (ext == "jpg" || ext == "jpeg") {
        success = stbi_write_jpg(filename, width, height, channels, data, 95);
    } else if (ext == "bmp") {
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



