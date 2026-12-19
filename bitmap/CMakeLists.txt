cmake_minimum_required(VERSION 3.28)
project(bitmap LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)

add_executable(bitmap)

target_include_directories(bitmap
        PRIVATE
            include
            include/images
            src
            src/images
)

target_sources(bitmap
        PUBLIC
            FILE_SET cxx_modules TYPE CXX_MODULES
            FILES
                include/utility.cppm
                include/colorizer.cppm
                include/file_loader.cppm
                include/images/Pixel.cppm
                include/images/Bitmap.cppm
                include/images/Histogram.cppm

        PRIVATE
            main.cpp
                src/colorizer.cpp
                src/file_loader.cpp
                src/images/Pixel.cpp
                src/images/Bitmap.cpp
                src/images/Histogram.cpp
)
