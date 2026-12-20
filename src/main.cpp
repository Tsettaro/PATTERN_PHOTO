#ifdef _OPENMP
#include <omp.h>
#else
#include <chrono>
#endif

#include "../include/Image.hpp"
#include "../include/ssd.hpp"

int main(int argc, char* argv[]) {
    if (argc != 3){
        std::cerr << "Usage: ./a.out name_photo pattern_photo" << std::endl;
        return -1;
    }
    try {
        GrayImage photo(argv[1]);
        GrayImage pattern(argv[2]);

        std::cout << "Кадр: " << photo.get_width() << "x" << photo.get_height() << std::endl;
        std::cout << "Шаблон: " << pattern.get_width() << "x" << pattern.get_height() << std::endl;

        SSD ssd(&photo, &pattern);
        #ifdef _OPENMP
        double t0 = omp_get_wtime();
        #else
        auto t0 = std::chrono::high_resolution_clock::now();
        #endif
        ssd.run();
        #ifdef _OPENMP
        double t1 = omp_get_wtime();
        double ms = (t1 - t0) * 1000.0;
        #else
        auto t1 = std::chrono::high_resolution_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        #endif
        std::cout << "Time of execution: " << ms << "ms" << std::endl;
    } catch(std::runtime_error& e){
        std::cerr << "ERROR: " << e.what();
        return -2;
    }
}
