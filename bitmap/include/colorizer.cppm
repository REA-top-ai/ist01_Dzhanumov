//
// Created by Бесхмельницкий Антон on 07.10.2026.
//
module;
#include <string>

export module utility.colorizer;

export namespace utility::colorizer {

    using namespace std;

    constexpr auto RESET { "\033[0m"};
    constexpr auto BOLD { "\033[1m"};

    constexpr auto RED { "\033[31m"};
    constexpr auto GREEN { "\033[32m"};
    constexpr auto BLUE { "\033[34m"};
    constexpr auto CYAN { "\033[36m"};
    constexpr auto MAGENTA { "\033[35m"};
    constexpr auto WHITE { "\033[37m"};
    constexpr auto BLACK { "\033[30m"};
    constexpr auto YELLOW { "\033[33m"};

    string setRGBColor( unsigned char r,  unsigned char g,  unsigned char b);
    string setRGBBackground( unsigned char r,  unsigned char g,  unsigned char b);
}