//
// Created by Бесхмельницкий Антон on 04.10.2026.
//
module;
#include <iostream>
#include <cmath>
module pixel;
import utility.colorizer;

#define PRINT_COLORED_PIXEL(R,G,B,Y) cout <<'\t'<< setRGBBackground(R, G, B) << "\tB:" << static_cast<int>(B) << "\tG:" << static_cast<int>(G)  << "\tR:" << static_cast<int>(R) << '\t' << RESET << WHITE << "\tY:" << static_cast<int>(Y) <<  RESET << endl

namespace images {
    unsigned char Pixel::calc_Y() const {
        return static_cast<unsigned char>(std::floor((0.2126)*R+0.7152*G));
    }

    Pixel::Pixel(const unsigned char r_, const unsigned char g_, const unsigned char b_) {
        R = r_;
        G = g_;
        B = b_;
        Y = calc_Y();
    }
}

namespace utility {
    using namespace std;
    using namespace utility::colorizer;

    void render_pixel(const images::Pixel & pixel) {
        const auto [b,g,r,y] = pixel;
        PRINT_COLORED_PIXEL(r,g,b,y);
    }
}