#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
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

struct Pixel {
    std::uint8_t R;
    std::uint8_t G;
    std::uint8_t B;
    double Y;

    Pixel(int red = 0, int green = 0, int blue = 0)
        : R(static_cast<std::uint8_t>(red)),
          G(static_cast<std::uint8_t>(green)),
          B(static_cast<std::uint8_t>(blue)),
          // Коэффициенты умножены на 10000, чтобы точно округлять значения вида N.5.
          Y((2126 * R + 7152 * G + 722 * B) / 10000.0) {}
};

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

std::vector<Pixel> readPalette(const Bytes& bytes, const BmpHeader& header) {
    const std::uint32_t maxColors = 1u << header.bitsPerPixel;
    const auto count = header.colorsUsed == 0 ? maxColors : header.colorsUsed;
    const std::uint64_t start = 14 + header.infoHeaderSize;
    if (count > maxColors || start + count * 4 > header.dataOffset) {
        throw std::runtime_error("Некорректная или неполная палитра");
    }

    std::vector<Pixel> palette;
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto offset = start + i * 4;
        palette.push_back({bytes[offset + 2], bytes[offset + 1], bytes[offset]});
    }
    return palette;
}

Pixel paletteColor(const std::vector<Pixel>& palette, unsigned index) {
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

std::size_t pixelCount(const BmpHeader& header, std::uint64_t height) {
    const auto count = static_cast<std::uint64_t>(header.width) * height;
    if (count > std::vector<Pixel>().max_size()) {
        throw std::runtime_error("Слишком много пикселей");
    }
    return static_cast<std::size_t>(count);
}

std::vector<Pixel> readStoredPixels(const Bytes& bytes, const BmpHeader& header,
                                    std::uint64_t height, std::uint64_t dataEnd) {
    const unsigned bits = header.bitsPerPixel;
    const auto width = static_cast<std::uint64_t>(header.width);
    const auto stride = ((width * bits + 31) / 32) * 4;
    if (height > (dataEnd - header.dataOffset) / stride) {
        throw std::runtime_error("Данные пикселей обрезаны");
    }

    std::vector<Pixel> pixels;
    pixels.reserve(pixelCount(header, height));

    if (bits <= 8) {
        const auto palette = readPalette(bytes, header);
        for (std::uint64_t y = 0; y < height; ++y) {
            const auto row = header.height < 0 ? y : height - 1 - y;
            const auto start = header.dataOffset + row * stride;
            for (std::uint64_t x = 0; x < width; ++x) {
                const auto index = packedIndex(bytes[start + x * bits / 8], x, bits);
                pixels.push_back(paletteColor(palette, index));
            }
        }
        return pixels;
    }

    const auto masks = readMasks(bytes, header);
    for (std::uint64_t y = 0; y < height; ++y) {
        const auto row = header.height < 0 ? y : height - 1 - y;
        const auto start = header.dataOffset + row * stride;
        for (std::uint64_t x = 0; x < width; ++x) {
            const auto pixel = littleEndian(bytes, start + x * (bits / 8), bits / 8);
            pixels.emplace_back(channel(pixel, masks[0]), channel(pixel, masks[1]),
                                channel(pixel, masks[2]));
        }
    }
    return pixels;
}

std::vector<Pixel> readRlePixels(const Bytes& bytes, const BmpHeader& header,
                                 std::uint64_t height, std::uint64_t dataEnd) {
    const auto palette = readPalette(bytes, header);
    std::vector<Pixel> pixels(pixelCount(header, height), palette.front());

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
                return pixels;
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

        const auto start = (height - 1 - row) * width + x;
        for (unsigned indexInRun = 0; indexInRun < length; ++indexInRun) {
            const auto colorIndex = count == 0
                ? packedIndex(bytes[position + indexInRun * bits / 8], indexInRun, bits)
                : packedIndex(value, indexInRun, bits);
            pixels[start + indexInRun] = paletteColor(palette, colorIndex);
        }
        x += length;
        position += paddedBytes;
    }
    throw std::runtime_error("В RLE отсутствует признак конца изображения");
}

std::vector<Pixel> readPixels(const Bytes& bytes, const BmpHeader& header,
                              std::uint64_t height) {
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
        return readStoredPixels(bytes, header, height, dataEnd);
    }
    if (header.compression == bitfields && (bits == 16 || bits == 32)) {
        return readStoredPixels(bytes, header, height, dataEnd);
    }
    if (header.height > 0 &&
        ((header.compression == rle4 && bits == 4) ||
         (header.compression == rle8 && bits == 8))) {
        return readRlePixels(bytes, header, height, dataEnd);
    }
    throw std::runtime_error("Неподдерживаемое сочетание глубины цвета и сжатия BMP");
}

using Histogram = std::array<std::uint64_t, 256>;

struct Histograms {
    Histogram Y{};
    Histogram R{};
    Histogram G{};
    Histogram B{};
};

struct Statistics {
    double mean;
    double median;
};

struct WhiteBalance {
    double target{};
    std::array<double, 3> gains{};
    std::array<Statistics, 3> statistics{};
    std::array<Histogram, 3> histograms{};
};

int histogramIndex(double value) {
    return static_cast<int>(std::lround(std::clamp(value, 0.0, 255.0)));
}

double histogramSum(const Histogram& histogram) {
    double sum = 0;
    for (std::size_t i = 0; i < histogram.size(); ++i) {
        sum += static_cast<double>(i) * histogram[i];
    }
    return sum;
}

double histogramMedian(const Histogram& histogram, std::uint64_t count) {
    const auto left = (count - 1) / 2;
    const auto right = count / 2;
    std::uint64_t cumulative = 0;
    int lower = -1;
    for (std::size_t i = 0; i < histogram.size(); ++i) {
        cumulative += histogram[i];
        if (lower == -1 && cumulative > left) {
            lower = static_cast<int>(i);
        }
        if (cumulative > right) {
            return (lower + static_cast<double>(i)) / 2;
        }
    }
    throw std::logic_error("Размер гистограммы не совпадает с числом пикселей");
}

int imageHeight(const BmpHeader& header) {
    if (header.height == std::numeric_limits<std::int32_t>::min()) {
        throw std::runtime_error("Высота изображения не помещается в int");
    }
    return header.height < 0 ? -header.height : header.height;
}

class Bitmap {
public:
    Bitmap(const Bytes& bytes, const BmpHeader& header)
        : width(header.width),
          height(imageHeight(header)),
          pixels(readPixels(bytes, header, height)) {
        for (const auto& pixel : pixels) {
            ++histograms.Y[histogramIndex(pixel.Y)];
            ++histograms.R[pixel.R];
            ++histograms.G[pixel.G];
            ++histograms.B[pixel.B];
            luminanceSum += pixel.Y;
        }
    }

    Pixel GetPixel(int x, int y) const {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            throw std::out_of_range("Координаты пикселя вне изображения");
        }
        return pixels[static_cast<std::size_t>(y) * width + x];
    }

    int Width() const { return width; }
    int Height() const { return height; }

    const Histograms& GetHistograms() const { return histograms; }

    Statistics EvaluateExposure() const {
        return {luminanceSum / pixels.size(), histogramMedian(histograms.Y, pixels.size())};
    }

    WhiteBalance EvaluateWhiteBalance() const {
        const auto count = pixels.size();
        const std::array<double, 3> means{
            histogramSum(histograms.R) / count,
            histogramSum(histograms.G) / count,
            histogramSum(histograms.B) / count,
        };

        WhiteBalance result;
        result.target = *std::max_element(means.begin(), means.end());
        std::array<double, 3> correctedSums{};
        for (std::size_t channel = 0; channel < means.size(); ++channel) {
            // Полностью отсутствующий канал остаётся нулевым.
            result.gains[channel] = means[channel] == 0 ? 1 : result.target / means[channel];
        }

        for (const auto& pixel : pixels) {
            const std::array values{pixel.R, pixel.G, pixel.B};
            for (std::size_t channel = 0; channel < values.size(); ++channel) {
                const double corrected = std::min(values[channel] * result.gains[channel], 255.0);
                ++result.histograms[channel][histogramIndex(corrected)];
                correctedSums[channel] += corrected;
            }
        }

        for (std::size_t channel = 0; channel < means.size(); ++channel) {
            result.statistics[channel] = {
                correctedSums[channel] / count,
                histogramMedian(result.histograms[channel], count),
            };
        }
        return result;
    }

    void WriteFocusMap(const std::filesystem::path& path) const {
        writeMap(path, [this](int x, int y) {
            const auto sample = [this](int x, int y) {
                return GetPixel(std::clamp(x, 0, width - 1),
                                std::clamp(y, 0, height - 1)).Y;
            };
            // Операторы Собеля по горизонтали и вертикали.
            const double dx = sample(x + 1, y - 1) + 2 * sample(x + 1, y) + sample(x + 1, y + 1)
                            - sample(x - 1, y - 1) - 2 * sample(x - 1, y) - sample(x - 1, y + 1);
            const double dy = sample(x - 1, y + 1) + 2 * sample(x, y + 1) + sample(x + 1, y + 1)
                            - sample(x - 1, y - 1) - 2 * sample(x, y - 1) - sample(x + 1, y - 1);
            const int strength = histogramIndex(std::hypot(dx, dy) / 4);
            return Pixel(strength, strength, strength);
        });
    }

    void WriteFalseColor(const std::filesystem::path& path) const {
        writeMap(path, [this](int x, int y) {
            const double luminance = GetPixel(x, y).Y;
            if (luminance < 32) return Pixel(0, 0, 255);
            if (luminance < 96) return Pixel(0, 255, 255);
            if (luminance < 160) return Pixel(0, 255, 0);
            if (luminance < 224) return Pixel(255, 255, 0);
            return Pixel(255, 0, 0);
        });
    }

private:
    template <class MapColor>
    void writeMap(const std::filesystem::path& path, MapColor mapColor) const {
        std::ofstream file(path, std::ios::binary);
        if (!file) {
            throw std::runtime_error("Не удалось создать карту " + path.string());
        }
        file << "P6\n" << width << ' ' << height << "\n255\n";
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const auto pixel = mapColor(x, y);
                const std::array rgb{pixel.R, pixel.G, pixel.B};
                file.write(reinterpret_cast<const char*>(rgb.data()), rgb.size());
            }
        }
        file.close();
        if (!file) {
            throw std::runtime_error("Не удалось записать карту " + path.string());
        }
    }

    int width;
    int height;
    std::vector<Pixel> pixels;
    Histograms histograms{};
    double luminanceSum = 0;
};

void printCorner(std::string_view name, Pixel pixel) {
    std::cout << name << ": R: " << static_cast<int>(pixel.R)
              << " G: " << static_cast<int>(pixel.G)
              << " B: " << static_cast<int>(pixel.B) << '\n';
}

void printAnalysis(const Bitmap& bitmap) {
    const auto exposure = bitmap.EvaluateExposure();
    const auto balance = bitmap.EvaluateWhiteBalance();
    const auto& histograms = bitmap.GetHistograms();

    std::cout << std::fixed << std::setprecision(4)
              << "\nЭкспозиция Y: среднее " << exposure.mean
              << ", медиана " << exposure.median << '\n'
              << "Цель баланса белого: " << balance.target << '\n';

    constexpr std::string_view channels = "RGB";
    for (std::size_t i = 0; i < channels.size(); ++i) {
        const auto& stats = balance.statistics[i];
        std::cout << channels[i] << " после баланса белого: усиление " << balance.gains[i]
                  << ", среднее " << stats.mean << ", медиана " << stats.median << '\n';
    }

    std::cout << "\nУровень,Y,R,G,B,R после баланса,G после баланса,B после баланса\n";
    for (std::size_t i = 0; i < histograms.Y.size(); ++i) {
        std::cout << i << ',' << histograms.Y[i] << ',' << histograms.R[i] << ','
                  << histograms.G[i] << ',' << histograms.B[i] << ','
                  << balance.histograms[0][i] << ',' << balance.histograms[1][i] << ','
                  << balance.histograms[2][i] << '\n';
    }
}

}  // namespace

int main(int argc, char** argv) {
    const bool writeMaps = argc == 4 && std::string_view(argv[2]) == "--maps";
    if (argc > 2 && !writeMaps) {
        std::cerr << "Использование: bitmap [файл.bmp [--maps префикс]]\n";
        return 1;
    }
    std::filesystem::path path = argc > 1 ? argv[1] : "Rufous-Hummingbird_16_colors.bmp";
    try {
        if (argc == 1 && !std::filesystem::exists(path)) {
            path = "bitmap" / path;
        }

        const auto bytes = readFile(path);
        const auto header = readHeader(bytes);
        printHeader(header);

        const Bitmap bitmap(bytes, header);
        const int right = bitmap.Width() - 1;
        const int bottom = bitmap.Height() - 1;
        printCorner("Верхний левый", bitmap.GetPixel(0, 0));
        printCorner("Верхний правый", bitmap.GetPixel(right, 0));
        printCorner("Нижний левый", bitmap.GetPixel(0, bottom));
        printCorner("Нижний правый", bitmap.GetPixel(right, bottom));

        printAnalysis(bitmap);
        if (writeMaps) {
            const std::string prefix = argv[3];
            bitmap.WriteFocusMap(prefix + "-focus.ppm");
            bitmap.WriteFalseColor(prefix + "-false-color.ppm");
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << " (" << path.string() << ")\n";
        return 1;
    }
    return 0;
}
