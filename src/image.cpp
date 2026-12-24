#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "../include/Image.hpp"
#include <stdexcept>

Image::Image(const char* filename) {
    int channels = 0;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 3);
    if (data == nullptr)
        throw std::runtime_error("failed to load image\n");
    
    pixels.resize(width * height * 3);
    for (size_t i = 0; i < pixels.size(); i++){
        pixels[i] = data[i] / 255.;
    }
    stbi_image_free(data);
};