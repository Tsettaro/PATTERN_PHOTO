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
    Image* image;
    Image* pattern;

    void jet_colormap(float t, unsigned char& r, unsigned char& g, unsigned char& b);
public:
    SSD(Image* image, Image *pattern);
    void build_map(Image* image, Image *pattern);
    void run();
    void save_heatmap(const char* filename, std::vector<float>& result,
                  int out_W, int out_H, float gamma = 3.0f);
};