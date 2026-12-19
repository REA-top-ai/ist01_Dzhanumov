//
// Created by Бесхмельницкий Антон on 04.10.2026.
//
export module pixel;

namespace images {
    export struct Pixel {
    private:
        [[nodiscard]] unsigned char calc_Y() const;
    public:
        unsigned char B{};
        unsigned char G{};
        unsigned char R{};
        unsigned char Y{};

        Pixel() = default;
        Pixel(unsigned char r_, unsigned char g_, unsigned char b_);
    };
}

namespace utility {
    export void render_pixel(const images::Pixel & pixel);
}
