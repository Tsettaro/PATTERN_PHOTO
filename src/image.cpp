#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "../include/Image.hpp"
#include <stdexcept>

GrayImage::GrayImage(char* filename) {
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