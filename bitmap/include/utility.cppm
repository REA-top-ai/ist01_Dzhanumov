//
// Created by Бесхмельницкий Антон on 06.10.2026.
//
export module utility;

namespace utility {
    export constexpr auto FILE_CANT_OPEN = R"(Error: Could not open file.)";
    export constexpr auto FILE_IS_NOT_A_BITMAP = R"(Failed to check signature : its not bitmap file!)";
    export constexpr auto FILE_IS_EMPTY = R"(Bitmap file is empty, or failed to load!)";
}
