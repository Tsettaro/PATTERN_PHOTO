#include "../include/ssd.hpp"
#include <stdexcept>

SSD::SSD(GrayImage* image, GrayImage *pattern)
    : image(image), pattern(pattern) {
    int _WP = pattern->get_width(), _HP = pattern->get_height();
    int _WI = image->get_width(), _HI = image->get_height();
    
    if (_WP > _WI || _HP > _HI)
        throw std::runtime_error("width or/and height of template more than image's\n");
        
    map.out_W = _WI - _WP + 1;
    map.out_H = _HI - _HP + 1;
    result.resize(map.out_W * map.out_H);
}

void SSD::run(){
    int _WP = pattern->get_width(), _HP = pattern->get_height();
    int _WI = image->get_width(), _HI = image->get_height();

    // if (_WP > _WI || _HP > _HI)
    //     throw std::runtime_error("width or/and height of template more than image's\n");

    // map.out_W = _WI - _WP + 1;
    // map.out_H = _HI - _HP + 1;
    // result.resize(map.out_W * map.out_H);

    for (int y = 0; y < map.out_H; ++y) {
        for (int x = 0; x < map.out_W; ++x) {
            double acc = 0.0;
            for (int j = 0; j < _HP; ++j) {
                float* row_i = &(*image)[(y + j) * _WI + x];
                float* row_t = &(*pattern)[j * _WP];
                for (int i = 0; i < _WP; ++i) {
                    double diff = row_i[i] - row_t[i];
                    acc += diff * diff;
                }
            }
            result[y * map.out_W + x] = static_cast<float>(acc);
        }
    }
}