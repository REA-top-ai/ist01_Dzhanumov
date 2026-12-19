//
// Created by Бесхмельницкий Антон on 07.10.2026.
//
module;
#include <string>

module utility.colorizer;

namespace utility::colorizer {
    using namespace std;

    string setRGBColor(const unsigned char r, const unsigned char g, const unsigned char b) {
        return "\033[38;2;" + to_string(r) + ";" + to_string(g) + ";" + to_string(b) + "m";
    }

    string setRGBBackground(const unsigned char r, const unsigned char g, const unsigned char b) {
        return "\033[48;2;" + to_string(r) + ";" + to_string(g) + ";" + to_string(b) + "m";
    }
}