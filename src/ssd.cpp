#include "../include/ssd.hpp"
#include <stdexcept>
#include <algorithm>
#include <cmath>

SSD::SSD(Image* image, Image *pattern)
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

    #ifdef _OPENMP
    #pragma omp parallel for schedule(static)
    #endif
    for (int y = 0; y < map.out_H; ++y) {
        for (int x = 0; x < map.out_W; ++x) {
            double acc = 0.0;
            for (int j = 0; j < _HP; ++j) {
                float* row_i = &(*image)[((y + j) * _WI + x) * 3];
                float* row_t = &(*pattern)[j * _WP * 3];
                for (int i = 0; i < _WP * 3; ++i) {
                    double diff = row_i[i] - row_t[i];
                    acc += diff * diff;
                }
            }
            result[y * map.out_W + x] = static_cast<float>(acc);
        }
    }
    save_heatmap("images/heatmap.png", result, map.out_W, map.out_H, 3.0f);
}

//  Функция вычисляет соответствующие значения красного, зеленого и синего компонентов цвета, записывая их в ссылки r, g и b.
void SSD::jet_colormap(float t, unsigned char& r, unsigned char& g, unsigned char& b) {
    t = std::clamp(t, 0.0f, 1.0f);
    float rf = std::clamp(1.5f - std::abs(4.0f * t - 3.0f), 0.0f, 1.0f);
    float gf = std::clamp(1.5f - std::abs(4.0f * t - 2.0f), 0.0f, 1.0f);
    float bf = std::clamp(1.5f - std::abs(4.0f * t - 1.0f), 0.0f, 1.0f);

    r = static_cast<unsigned char>(rf * 255.0f);
    g = static_cast<unsigned char>(gf * 255.0f);
    b = static_cast<unsigned char>(bf * 255.0f);
}

void SSD::save_heatmap(const char* filename, std::vector<float>& result,
                  int out_W, int out_H, float gamma) {
    auto [min_it, max_it] = std::minmax_element(result.begin(), result.end());
    float min_val = *min_it, max_val = *max_it;
    float range = max_val - min_val;

    std::vector<unsigned char> rgb(out_W * out_H * 3);

    for (int i = 0; i < out_W * out_H; ++i) {
        // Инвертируем: наименьший SSD красным
        float norm = (range > 1e-12f) ? (1.0f - (result[i] - min_val) / range) : 0.0f;
        float boosted = std::pow(norm, gamma);

        jet_colormap(boosted, rgb[i * 3 + 0], rgb[i * 3 + 1], rgb[i * 3 + 2]);
    }

    stbi_write_png(filename, out_W, out_H, 3, rgb.data(), out_W * 3);
}