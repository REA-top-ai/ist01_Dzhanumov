#include <array>
#include <bit>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace {

using Bytes = std::vector<std::uint8_t>;

constexpr std::uint32_t uncompressed = 0;
constexpr std::uint32_t rle8 = 1;
constexpr std::uint32_t rle4 = 2;
constexpr std::uint32_t bitfields = 3;

struct BmpHeader {
    std::uint32_t fileSize;
    std::uint16_t reserved1;
    std::uint16_t reserved2;
    std::uint32_t dataOffset;
    std::uint32_t infoHeaderSize;
    std::int32_t width;
    std::int32_t height;
    std::uint16_t planes;
    std::uint16_t bitsPerPixel;
    std::uint32_t compression;
    std::uint32_t imageSize;
    std::int32_t xPixelsPerMeter;
    std::int32_t yPixelsPerMeter;
    std::uint32_t colorsUsed;
    std::uint32_t colorsImportant;
};

struct Color {
    int red;
    int green;
    int blue;
};

struct Corner {
    std::string_view name;
    std::uint64_t x;
    std::uint64_t row;
    Color color{};
};

using Corners = std::array<Corner, 4>;
using Masks = std::array<std::uint32_t, 3>;

std::uint32_t littleEndian(const Bytes& bytes, std::uint64_t offset, int count) {
    std::uint32_t value = 0;
    for (int i = count - 1; i >= 0; --i) {
        value = value * 256 + bytes[offset + i];
    }
    return value;
}

Bytes readFile(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Не удалось открыть файл");
    }

    const auto size = file.tellg();
    if (size < 0 || static_cast<std::uint64_t>(size) > UINT32_MAX) {
        throw std::runtime_error("Недопустимый размер файла BMP");
    }

    Bytes bytes(static_cast<std::size_t>(size));
    file.seekg(0);
    if (!bytes.empty() &&
        !file.read(reinterpret_cast<char*>(bytes.data()), size)) {
        throw std::runtime_error("Не удалось прочитать файл");
    }
    return bytes;
}

BmpHeader readHeader(const Bytes& bytes) {
    if (bytes.size() < 2 || bytes[0] != 'B' || bytes[1] != 'M') {
        throw std::runtime_error("Нет сигнатуры BM");
    }
    if (bytes.size() < 54) {
        throw std::runtime_error("Заголовок BMP обрезан");
    }

    const BmpHeader header{
        .fileSize = littleEndian(bytes, 2, 4),
        .reserved1 = static_cast<std::uint16_t>(littleEndian(bytes, 6, 2)),
        .reserved2 = static_cast<std::uint16_t>(littleEndian(bytes, 8, 2)),
        .dataOffset = littleEndian(bytes, 10, 4),
        .infoHeaderSize = littleEndian(bytes, 14, 4),
        .width = static_cast<std::int32_t>(littleEndian(bytes, 18, 4)),
        .height = static_cast<std::int32_t>(littleEndian(bytes, 22, 4)),
        .planes = static_cast<std::uint16_t>(littleEndian(bytes, 26, 2)),
        .bitsPerPixel = static_cast<std::uint16_t>(littleEndian(bytes, 28, 2)),
        .compression = littleEndian(bytes, 30, 4),
        .imageSize = littleEndian(bytes, 34, 4),
        .xPixelsPerMeter = static_cast<std::int32_t>(littleEndian(bytes, 38, 4)),
        .yPixelsPerMeter = static_cast<std::int32_t>(littleEndian(bytes, 42, 4)),
        .colorsUsed = littleEndian(bytes, 46, 4),
        .colorsImportant = littleEndian(bytes, 50, 4),
    };

    switch (header.infoHeaderSize) {
        case 40: case 52: case 56: case 108: case 124:
            break;
        default:
            throw std::runtime_error("Неподдерживаемый тип заголовка BMP");
    }
    const std::uint64_t infoEnd = 14 + header.infoHeaderSize;
    if (infoEnd > header.dataOffset || header.dataOffset > bytes.size() ||
        (header.fileSize != 0 &&
         (header.fileSize < header.dataOffset || header.fileSize > bytes.size()))) {
        throw std::runtime_error("Некорректный размер или смещение данных BMP");
    }
    if (header.width <= 0 || header.height == 0 || header.planes != 1) {
        throw std::runtime_error("Некорректные размеры изображения или число плоскостей");
    }
    return header;
}

void printHeader(const BmpHeader& header) {
    std::cout << "Сигнатура: BM\n"
              << "Размер файла: " << header.fileSize << '\n'
              << "Зарезервировано (1): " << header.reserved1 << '\n'
              << "Зарезервировано (2): " << header.reserved2 << '\n'
              << "Смещение пикселей: " << header.dataOffset << '\n'
              << "Размер заголовка изображения: " << header.infoHeaderSize << '\n'
              << "Ширина: " << header.width << '\n'
              << "Высота: " << header.height << '\n'
              << "Число плоскостей: " << header.planes << '\n'
              << "Бит на пиксель: " << header.bitsPerPixel << '\n'
              << "Сжатие: " << header.compression << '\n'
              << "Размер данных изображения: " << header.imageSize << '\n'
              << "Пикселей на метр по X: " << header.xPixelsPerMeter << '\n'
              << "Пикселей на метр по Y: " << header.yPixelsPerMeter << '\n'
              << "Цветов использовано: " << header.colorsUsed << '\n'
              << "Важных цветов: " << header.colorsImportant << '\n';
}

std::vector<Color> readPalette(const Bytes& bytes, const BmpHeader& header) {
    const std::uint32_t maxColors = 1u << header.bitsPerPixel;
    const auto count = header.colorsUsed == 0 ? maxColors : header.colorsUsed;
    const std::uint64_t start = 14 + header.infoHeaderSize;
    if (count > maxColors || start + count * 4 > header.dataOffset) {
        throw std::runtime_error("Некорректная или неполная палитра");
    }

    std::vector<Color> palette;
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto offset = start + i * 4;
        palette.push_back({bytes[offset + 2], bytes[offset + 1], bytes[offset]});
    }
    return palette;
}

Color paletteColor(const std::vector<Color>& palette, unsigned index) {
    if (index >= palette.size()) {
        throw std::runtime_error("Индекс цвета выходит за пределы палитры");
    }
    return palette[index];
}

unsigned packedIndex(std::uint8_t byte, std::uint64_t x, unsigned bits) {
    const unsigned pixelsPerByte = 8 / bits;
    const unsigned shift = (pixelsPerByte - 1 - x % pixelsPerByte) * bits;
    return (byte >> shift) & ((1u << bits) - 1);
}

Masks readMasks(const Bytes& bytes, const BmpHeader& header) {
    if (header.compression == uncompressed) {
        if (header.bitsPerPixel == 16) {
            return {0x7C00, 0x03E0, 0x001F};
        }
        return {0x00FF0000, 0x0000FF00, 0x000000FF};
    }

    constexpr std::uint64_t maskOffset = 14 + 40;
    if (maskOffset + 12 > header.dataOffset) {
        throw std::runtime_error("Не удалось прочитать маски RGB");
    }
    const Masks masks{
        littleEndian(bytes, maskOffset, 4),
        littleEndian(bytes, maskOffset + 4, 4),
        littleEndian(bytes, maskOffset + 8, 4),
    };
    std::uint32_t used = 0;
    for (const auto mask : masks) {
        if (mask == 0 || (mask & used) != 0 ||
            (header.bitsPerPixel == 16 && mask > 0xFFFF)) {
            throw std::runtime_error("Некорректная маска RGB");
        }
        const auto normalized = mask >> std::countr_zero(mask);
        if ((normalized & (normalized + 1)) != 0) {
            throw std::runtime_error("Некорректная маска RGB");
        }
        used |= mask;
    }
    return masks;
}

int channel(std::uint32_t pixel, std::uint32_t mask) {
    const auto shift = std::countr_zero(mask);
    const auto value = (pixel & mask) >> shift;
    const auto maxValue = mask >> shift;
    return (static_cast<std::uint64_t>(value) * 255 + maxValue / 2) / maxValue;
}

void readStoredCorners(const Bytes& bytes, const BmpHeader& header,
                       std::uint64_t height, std::uint64_t dataEnd, Corners& corners) {
    const unsigned bits = header.bitsPerPixel;
    const auto rowBits = static_cast<std::uint64_t>(header.width) * bits;
    const auto stride = ((rowBits + 31) / 32) * 4;
    if (height > (dataEnd - header.dataOffset) / stride) {
        throw std::runtime_error("Данные пикселей обрезаны");
    }

    if (bits <= 8) {
        const auto palette = readPalette(bytes, header);
        for (auto& corner : corners) {
            const auto offset = header.dataOffset + corner.row * stride + corner.x * bits / 8;
            corner.color = paletteColor(palette, packedIndex(bytes[offset], corner.x, bits));
        }
        return;
    }

    const auto masks = readMasks(bytes, header);
    for (auto& corner : corners) {
        const auto offset = header.dataOffset + corner.row * stride + corner.x * (bits / 8);
        const auto pixel = littleEndian(bytes, offset, bits / 8);
        corner.color = {channel(pixel, masks[0]), channel(pixel, masks[1]),
                        channel(pixel, masks[2])};
    }
}

void readRleCorners(const Bytes& bytes, const BmpHeader& header,
                    std::uint64_t height, std::uint64_t dataEnd, Corners& corners) {
    const auto palette = readPalette(bytes, header);
    for (auto& corner : corners) {
        corner.color = palette.front();
    }

    const auto width = static_cast<std::uint64_t>(header.width);
    const unsigned bits = header.bitsPerPixel;
    std::uint64_t position = header.dataOffset;
    std::uint64_t x = 0;
    std::uint64_t row = 0;

    while (dataEnd - position >= 2) {
        const unsigned count = bytes[position++];
        const unsigned value = bytes[position++];
        if (count == 0 && value <= 2) {
            if (value == 1) {
                return;
            }
            if (value == 0) {
                x = 0;
                ++row;
                if (row > height) {
                    throw std::runtime_error("RLE выходит за пределы изображения");
                }
            } else {
                if (dataEnd - position < 2) {
                    throw std::runtime_error("Команда смещения RLE обрезана");
                }
                x += bytes[position++];
                row += bytes[position++];
                if (x > width || row >= height) {
                    throw std::runtime_error("Смещение RLE выходит за пределы изображения");
                }
            }
            continue;
        }

        // При count == 0 индексы лежат после команды, с выравниванием до двух байтов.
        const unsigned length = count == 0 ? value : count;
        const unsigned literalBytes = count == 0 ? (length * bits + 7) / 8 : 0;
        const unsigned paddedBytes = literalBytes + literalBytes % 2;
        if (row >= height || length > width - x || paddedBytes > dataEnd - position) {
            throw std::runtime_error("Некорректная или обрезанная серия RLE");
        }

        for (auto& corner : corners) {
            if (corner.row != row || corner.x < x || corner.x >= x + length) {
                continue;
            }
            const auto indexInRun = corner.x - x;
            const auto colorIndex = count == 0
                ? packedIndex(bytes[position + indexInRun * bits / 8], indexInRun, bits)
                : packedIndex(value, indexInRun, bits);
            corner.color = paletteColor(palette, colorIndex);
        }
        x += length;
        position += paddedBytes;
    }
    throw std::runtime_error("В RLE отсутствует признак конца изображения");
}

Corners readCorners(const Bytes& bytes, const BmpHeader& header) {
    const auto width = static_cast<std::uint64_t>(header.width);
    const auto signedHeight = static_cast<std::int64_t>(header.height);
    const auto height = static_cast<std::uint64_t>(signedHeight < 0 ? -signedHeight : signedHeight);
    const auto top = header.height < 0 ? 0 : height - 1;
    const auto bottom = header.height < 0 ? height - 1 : 0;
    Corners corners{{
        {"Верхний левый", 0, top},
        {"Верхний правый", width - 1, top},
        {"Нижний левый", 0, bottom},
        {"Нижний правый", width - 1, bottom},
    }};

    // Некоторые BMP хранят после пикселей профиль цвета, поэтому используем размер данных.
    std::uint64_t dataEnd = header.fileSize == 0 ? bytes.size() : header.fileSize;
    if (header.imageSize != 0) {
        if (header.imageSize > dataEnd - header.dataOffset) {
            throw std::runtime_error("Данные пикселей обрезаны");
        }
        dataEnd = static_cast<std::uint64_t>(header.dataOffset) + header.imageSize;
    }

    const auto bits = header.bitsPerPixel;
    if (header.compression == uncompressed &&
        (bits == 1 || bits == 4 || bits == 8 || bits == 16 || bits == 24 || bits == 32)) {
        readStoredCorners(bytes, header, height, dataEnd, corners);
    } else if (header.compression == bitfields && (bits == 16 || bits == 32)) {
        readStoredCorners(bytes, header, height, dataEnd, corners);
    } else if (header.height > 0 &&
               ((header.compression == rle4 && bits == 4) ||
                (header.compression == rle8 && bits == 8))) {
        readRleCorners(bytes, header, height, dataEnd, corners);
    } else {
        throw std::runtime_error("Неподдерживаемое сочетание глубины цвета и сжатия BMP");
    }
    return corners;
}

}  // namespace

int main(int argc, char** argv) {
    std::filesystem::path path = argc > 1 ? argv[1] : "Rufous-Hummingbird_16_colors.bmp";
    try {
        if (argc == 1 && !std::filesystem::exists(path)) {
            path = "bitmap" / path;
        }
        const auto bytes = readFile(path);
        const auto header = readHeader(bytes);
        printHeader(header);
        for (const auto& corner : readCorners(bytes, header)) {
            const auto& color = corner.color;
            std::cout << corner.name << ": R: " << color.red
                      << " G: " << color.green << " B: " << color.blue << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << " (" << path.string() << ")\n";
        return 1;
    }
    return 0;
}
