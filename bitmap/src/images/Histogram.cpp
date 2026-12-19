//
// Created by Бесхмельницкий Антон on 07.10.2026.
//
module;
#import <cmath>
#include <algorithm>
#include <iostream>

module histogram;
import pixel;
import utility.colorizer;

namespace images {
    using namespace std;
    using namespace utility::colorizer;

    void Histogram::build_histogram() {

        for (const Pixel& pixel : *_bitmap_pointer) {
            buckets_r[clamp<unsigned char>(pixel.R,0,255)]++;
            buckets_g[clamp<unsigned char>(pixel.G,0,255)]++;
            buckets_b[clamp<unsigned char>(pixel.B,0,255)]++;
            buckets_y[clamp<unsigned char>(pixel.Y,0,255)]++;
        }
    }

    long Histogram::summarize(const long *bucket, const int from, const int to) {
        long sum {0};
        for (int i = from; i < to; i++) {
            sum += bucket[i];
        }
        return sum;
    }

    long Histogram::get_max(const long *bucket, const int size) {
        long max {0};
        for (int i = 0; i < size; i++) {
            if (bucket[i] > max) max = bucket[i];
        }
        return max;
    }

    void Histogram::render(const long * bucket, int new_buckets, const char* color) {
        cout << color;

        for (int i = 0; i < new_buckets; i++) { cout << "_\t";} cout << endl; //renders top line

        long * dynamic_buckets = new long[new_buckets];
        int bucket_indexer = 255 / new_buckets;
        for (int i = 0; i < new_buckets; i++) {
            dynamic_buckets[i] = summarize(bucket, i * bucket_indexer, i * bucket_indexer + bucket_indexer);
        }

        long multiplier = get_max(dynamic_buckets, new_buckets) / 100 * 10; //this will be 10% gauge

        for (int i = 0; i < new_buckets; i++) {
            if (dynamic_buckets[i] / multiplier >= 9 ) cout << YELLOW;
            cout << "" << dynamic_buckets[i] / multiplier <<"\t";
            if (dynamic_buckets[i] / multiplier >= 9 ) cout << color;
        }cout << endl;

        for (int i = 0; i < new_buckets; i++) {
            cout << bucket_indexer*i << "\t";
        }cout << endl;
        cout <<RESET;
        delete [] dynamic_buckets;
    }

    long Histogram::calc_mean(const long *bucket) const {
        long sum {0};
        for (int i = 0; i < 256; i++) {
            sum += bucket[i] * i;
        }
        long pixels = _bitmap_pointer->size();
        return sum / pixels;
    }

    Histogram::Histogram(const Bitmap* bmp) {
        _bitmap_pointer = bmp;
        build_histogram();
        mean_r = calc_mean(buckets_r);
        mean_g = calc_mean(buckets_g);
        mean_b = calc_mean(buckets_b);
        mean_y = calc_mean(buckets_y);
    }

    void Histogram::render_r(const int new_buckets) const {
        render(buckets_r, new_buckets, RED);
    }

    void Histogram::render_g(int new_buckets) const {
        render(buckets_g, new_buckets, GREEN);

    }

    void Histogram::render_b(int new_buckets) const {
        render(buckets_b, new_buckets, BLUE);

    }

    void Histogram::render_y(int new_buckets) const {
        render(buckets_y, new_buckets, WHITE);
    }
}
