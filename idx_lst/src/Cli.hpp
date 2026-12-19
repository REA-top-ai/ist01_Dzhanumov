#pragma once

#include <charconv>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

inline int parseNumber(std::string_view text) {
    const std::string original(text);
    // from_chars для целых принимает минус, а плюс обрабатываем сами.
    if (!text.empty() && text.front() == '+') {
        text.remove_prefix(1);
        if (!text.empty() && text.front() == '-') {
            throw std::invalid_argument("Неверное целое число: " + original);
        }
    }
    if (!text.empty()) {
        int value = 0;
        const auto* end = text.data() + text.size();
        const auto result = std::from_chars(text.data(), end, value);
        // Проверяем и ошибку преобразования, и конец строки. Иначе 12abc могло бы стать числом 12.
        if (result.ec == std::errc{} && result.ptr == end) {
            return value;
        }
    }
    throw std::invalid_argument("Неверное целое число: " + original);
}

template <class Action>
int runCommand(Action action) {
    try {
        action();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
