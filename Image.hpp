#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <vector>
#include <iostream>

struct Warm_map {
    int out_W;
    int out_H;
};

class GrayImage {
    int width = 0;
    int height = 0;
    std::vector<float> pixels;
public:
    GrayImage() = default;
    GrayImage(char* filename) {
        int channels = 0;
        unsigned char* data = stbi_load(filename, &width, &height, &channels, 1);
        if (data == nullptr)
            throw std::runtime_error("failed in creating grey photo\n");
    
        pixels.resize(width * height);
        for (int i = 0; i < width * height; i++){
            pixels[i] = data[i] / 255.;
        }
        stbi_image_free(data);
    };

    int get_width() {return width;}
    int get_height() {return height;}

};