//
// Created by Бесхмельницкий Антон on 07.10.2026.
//
module;
#include <fstream>
module utility.file_loader;
import utility;

namespace utility {
     void load_file_bytes(const char* path, char * buffer, const long long size, const long long offset) {
        std::ifstream file(path, std::ios::binary);
        if (!file) { return throw std::runtime_error(FILE_CANT_OPEN); }
        file.seekg(offset);
        file.read(buffer, size);
    }

    char * load_file_bytes(const char* path, const long long size, const long long offset) {
         auto * buffer = new char[size];
         try {
             load_file_bytes(path, buffer, size, offset);
         }
         catch (std::exception & e) {
             delete[] buffer;
             throw;
         }
         return buffer;
     }
}