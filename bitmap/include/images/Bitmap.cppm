//
// Created by Бесхмельницкий Антон on 01.10.2026.
//

export module bitmap;
import pixel;

namespace images
{
    constexpr auto BITMAP_OUT_OF_BOUNDS = "out of image bounds";
    export class Bitmap {
        struct __attribute__((packed)) BitmapHeaders {
            unsigned char bitmap_signature [2]{};
            int bitmap_file_size {0};
            int reserved {0};
            int bitmap_data_offset{0};
            int bitmap_info_header_size {0};
            int bitmap_width {0};
            int bitmap_height {0};
            short bitmap_planes {0};
            short bitmap_bits_per_pixel {0};
            int bitmap_compression {0};
            int bitmap_image_size {0};
            int bitmap_XpixelsPerM {0};
            int bitmap_YpixelsPerM {0};
            int bitmap_ColorsUsed {0};
            int bitmap_ColorsImportant {0};
        };

        struct __attribute__((packed)) Pixel_raw {
            unsigned char b;
            unsigned char g;
            unsigned char r;
        };
        union Internal_Pixels{
            char * _pixels_raw;
            Pixel_raw * _pixels;
        };

        /**
         * internal representation of pixels
         */
        Internal_Pixels _pixels{};

        /**
         * check if file is BMP formated, by checking magic bytes in header
         * @return true if BM found, false if not
         */
        [[nodiscard]] bool check_signature () const noexcept;

        [[nodiscard]] bool check_file_not_corrupted() const noexcept;

        /**
         * Converts raw pixel into pixel with Y (Luminance)
         * @param raw pointer on pixel
         * @return Pixel with luminance calculated
         */
        [[nodiscard]] static Pixel to_pixel(Pixel_raw *raw);

    public:

        class Iterator {
            const Bitmap* bmp_;
            long long idx_;
        public:
            Iterator(const Bitmap* bmp, const long long idx);

            Pixel operator*() const;

            Iterator& operator++();

            bool operator!=(const Iterator& other) const;
        };

        Pixel operator[] (long long index) const;

        [[nodiscard]] Iterator begin() const;

        [[nodiscard]] Iterator end()   const;

        [[nodiscard]] long long size() const;

        BitmapHeaders * headers;

        int width;

        int height;

        /**
         * Constructs Bitmap
         * @param path path to BMP file
         */
        explicit Bitmap(const char* path);

        ~Bitmap();

        /**
         * Get's pixel from bitmap by coordinates
         * @param x coordinate
         * @param y coordinate
         * @return Pixel with luminance
         */
        [[nodiscard]] Pixel get_pixel(int x, int y) const;
    };
}
