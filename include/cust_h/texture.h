#pragma once

struct Texture {
    unsigned int id = 0;
    int w = 0, h = 0;
};

bool load_texture(const char* path, Texture& out);