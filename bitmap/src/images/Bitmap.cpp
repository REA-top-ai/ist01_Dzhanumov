//
// Created by Бесхмельницкий Антон on 01.10.2026.
//
module;
#include <cassert>
#include <stdexcept>
module bitmap;
import utility;
import utility.colorizer;
import utility.file_loader;

namespace images {

    using namespace std;
    using namespace utility;

    bool Bitmap::check_signature() const noexcept {
        return headers->bitmap_signature[0] == 'B' && headers->bitmap_signature[1] == 'M';;
    }

    bool Bitmap::check_file_not_corrupted() const noexcept {
        return headers->bitmap_image_size = (headers->bitmap_height * headers->bitmap_width )* headers->bitmap_bits_per_pixel/8;
    }

    Pixel Bitmap::to_pixel(Pixel_raw *raw) {
        auto [b, g, r] = *raw;
        return {r, g, b};
    }

    Bitmap::Iterator::Iterator(const Bitmap *bmp, const long long idx): bmp_(bmp), idx_(idx) {}

    Pixel Bitmap::Iterator::operator*() const { return (*bmp_)[idx_]; }

    Bitmap::Iterator & Bitmap::Iterator::operator++() { ++idx_; return *this; }

    bool Bitmap::Iterator::operator!=(const Iterator &other) const { return idx_ != other.idx_; }

    Pixel Bitmap::operator[](const long long index) const {
        return to_pixel(&_pixels._pixels[index]);
    }

    Bitmap::Iterator Bitmap::begin() const { return {this, 0}; }

    Bitmap::Iterator Bitmap::end() const { return {this, size()}; }

    long long Bitmap::size() const {
        return height * width;
    }

    Bitmap::Bitmap(const char *path) {
        static_assert(sizeof(Pixel_raw) == 3, "Pixel struct size mismatch! Check alignment!");
        static_assert(sizeof(BitmapHeaders) == 54, "Bitmap headers struct size mismatch! Check alignment!");
        assert(path != nullptr);
        assert(sizeof(path) > 0);

        headers = load_file_bytes<BitmapHeaders>(path);

        if (!check_signature()) {throw runtime_error(FILE_IS_NOT_A_BITMAP);}
        if (!check_file_not_corrupted()) {throw runtime_error(FILE_IS_EMPTY);}

        height = headers->bitmap_height;
        width = headers->bitmap_width;

        _pixels = { new char[headers->bitmap_image_size]};
        load_file_bytes(path, _pixels._pixels_raw, headers->bitmap_image_size, headers->bitmap_data_offset);
    }

    Bitmap::~Bitmap() {
        delete headers;
        delete[] _pixels._pixels_raw;
    }

    Pixel Bitmap::get_pixel(const int x, const int y) const {
        if (x < 0 || x >= width || y < 0 && y >= height) {
            throw runtime_error(BITMAP_OUT_OF_BOUNDS);
        }
        const auto index = y * headers->bitmap_width + x;
        return to_pixel(&_pixels._pixels[index]);
    }
}