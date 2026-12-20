#ifdef _OPENMP
#include <omp.h>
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
        ssd.run();
    } catch(std::runtime_error& e){
        std::cerr << "ERROR: " << e.what();
        return -2;
    }
}
