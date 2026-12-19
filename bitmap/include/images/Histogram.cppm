//
// Created by Бесхмельницкий Антон on 07.10.2026.
//

export module histogram;
import bitmap;

namespace images{
    export class Histogram {
    private:
        void build_histogram();

        static long summarize(const long* bucket, int from, int to);

        static long get_max(const long * bucket, int size);
        const Bitmap * _bitmap_pointer;

        static void render(const long* bucket, int new_buckets, const char* color);
        long calc_mean(const long* bucket) const;
    public:
        long buckets_r [256]{};
        long buckets_g [256]{};
        long buckets_b [256]{};
        long buckets_y [256]{};

        long mean_r{};
        long mean_g{};
        long mean_b{};
        long mean_y{};

        explicit Histogram(const Bitmap * bmp);

        void render_r(int new_buckets) const;
        void render_g(int new_buckets) const;
        void render_b(int new_buckets) const;
        void render_y(int new_buckets) const;
    };
}
