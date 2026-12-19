//
// Created by Бесхмельницкий Антон on 07.10.2026.
//

export module utility.file_loader;
namespace utility {

    /**
     * Loads file bytes into provided array
     * @param path - path to file
     * @param buffer - buffer, to load into, should fit propper size
     * @param size - amount of bytes to load from file
     * @param offset - how many bytes to skip from start of the file
     *
     */
    export void load_file_bytes(const char* path, char * buffer, long long size, long long offset = 0);

    export char * load_file_bytes(const char* path, const long long size, const long long offset = 0);

    export template<typename T>
    void load_file_bytes(const char *path, T *buffer, const long long offset = 0) {
        load_file_bytes(path, reinterpret_cast<char *>(buffer), sizeof(T), offset);
    }
    export template<typename T>
    T * load_file_bytes(const char *path, const long long offset = 0) {
        return reinterpret_cast<T *> (load_file_bytes(path, sizeof(T), offset));
    }
}
