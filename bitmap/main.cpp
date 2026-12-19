#include <iostream>
import pixel;
import bitmap;
import utility.colorizer;
import histogram;
#define PRINT_INFO(MESSAGE) std::cout << BOLD << CYAN << MESSAGE << RESET
#define PRINT_ERROR(MESSAGE) std::cerr << RED << MESSAGE << RESET << std::endl

using namespace utility;
using namespace colorizer;
using namespace images;
int main(const int argc, char** argv) {
    cout << argv[0] << endl;
    const char* path = argc > 1 ? argv[1] : "images/lena.bmp";

    try {
        const Bitmap image(path);

        PRINT_INFO("bottom-left: ");
        render_pixel(image.get_pixel(0,0));

        PRINT_INFO("bottom-right: ");
        render_pixel(image.get_pixel(image.width-1,0));

        PRINT_INFO("upper-left: ");
        render_pixel(image.get_pixel(0,image.height-1));

        PRINT_INFO("upper-right: ");
        render_pixel(image.get_pixel(image.width-1,image.height-1));

        const Histogram histogram(&image);

        histogram.render_r(10);
        histogram.render_g(10);
        histogram.render_b(10);
        histogram.render_y(10);

        cout << CYAN  << "Means : "
             << RED   << histogram.mean_r << "\t"
             << GREEN << histogram.mean_g << "\t"
             << BLUE  << histogram.mean_b << "\t"
             << WHITE << histogram.mean_y << endl;
    }
    catch (std::exception & e) {
        PRINT_ERROR(e.what());
    }
    return 0;
}
        //lena.bmp
        //60    87      166     //39    41      71
        //76    113     195     //55    79      147

        //Rufous-Hummingbird.bmp
        //94    195     109     //85    44      89
        //101   193     122     //122   198     144
