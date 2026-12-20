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
    SSD(GrayImage* image, GrayImage *pattern);

    void build_map(GrayImage* image, GrayImage *pattern){
        return;
    }

};