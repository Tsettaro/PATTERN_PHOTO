#pragma once

#include <vector>
#include <iostream>
#include "Image.hpp"

struct Warm_map {
    int out_W;
    int out_H;
};

class SSD {
    Warm_map map;
    std::vector<float> result;

public:
    SSD(GrayImage* image, GrayImage *pattern){
        int _WP = pattern->get_width(), _HP = pattern->get_height();
        int _WI = image->get_width(), _HI = image->get_height();

        if (_WP > _WI || _HP > _HI)
            throw std::runtime_error("width or/and height of template more than image's\n");
        
        map.out_W = _WI - _WP + 1;
        map.out_H = _HI - _HP + 1;
        result.resize(map.out_W * map.out_H);
    }

    void build_map(GrayImage* image, GrayImage *pattern){
        return;
    }

};