#include <cstdint>
#include <fstream>
#include <iostream>

int main(int argc, char **argv) {
    const char *path =
        argc > 1 ? argv[1] : "bitmaps1/Rufous-Hummingbird_16_colors.bmp";
    std::ifstream file(path, std::ios::binary);

    if (!file) {
        std::cerr << "Не удалось открыть файл " << path << '\n';
        return 1;
    }

    char signature[2];

    if (!file.read(signature, 2)) {
        std::cerr << "Не удалось прочитать первые два байта\n";
        return 1;
    }

    std::cout << signature[0] << signature[1] << '\n';

    file.seekg(18, std::ios::beg);

    unsigned char bytes[4];
    if (!file.read(reinterpret_cast<char *>(bytes), 4)) {
        std::cerr << "Не удалось прочитать ширину\n";
        return 1;
    }

    std::uint32_t width = 0;
    for (int i = 3; i >= 0; --i) {
        width = width * 256 + bytes[i];
    }

    std::cout << "Ширина: " << width << '\n';

    if (!file.read(reinterpret_cast<char *>(bytes), 4)) {
        std::cerr << "Не удалось прочитать высоту\n";
        return 1;
    }

    std::uint32_t heightBytes = 0;
    for (int i = 3; i >= 0; --i) {
        heightBytes = heightBytes * 256 + bytes[i];
    }

    std::int32_t height = static_cast<std::int32_t>(heightBytes);
    std::cout << "Высота: " << height << '\n';

    return 0;
}
