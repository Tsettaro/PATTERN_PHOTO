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
    GrayImage* image;
    GrayImage* pattern;

    void jet_colormap(float t, unsigned char& r, unsigned char& g, unsigned char& b);
public:
    SSD(GrayImage* image, GrayImage *pattern);
    void build_map(GrayImage* image, GrayImage *pattern);
    void run();
    void save_heatmap(const char* filename, std::vector<float>& result,
                  int out_W, int out_H, float gamma = 3.0f);
};