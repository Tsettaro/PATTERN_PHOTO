#pragma once

#include "stb_image.h"
#include <vector>
#include <iostream>

class GrayImage {
    int width = 0;
    int height = 0;
    std::vector<float> pixels;
public:
    GrayImage() = default;
    GrayImage(char* filename);

    int get_width() {return width;}
    int get_height() {return height;}

};