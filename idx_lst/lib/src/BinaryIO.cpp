#include "BinaryIO.hpp"

#include <random>
#include <stdexcept>
#include <string>
#include <system_error>

namespace binary {

void expectMagic(std::ifstream& input, std::string_view magic) {
    std::string actual(magic.size(), '\0');
    if (!input.read(actual.data(), actual.size()) || actual != magic) {
        throw std::runtime_error("Неверная сигнатура бинарного файла");
    }
}

void expectSize(std::ifstream& input, std::uint64_t remaining) {
    // Меряем хвост файла и возвращаемся обратно, чтобы продолжить чтение с того же места.
    const auto current = input.tellg();
    input.seekg(0, std::ios::end);
    const auto end = input.tellg();
    if (current < 0 || end < current || static_cast<std::uint64_t>(end - current) != remaining) {
        throw std::runtime_error("Размер бинарного файла не соответствует заголовку");
    }
    input.seekg(current);
}

std::uint64_t readUnsigned(std::istream& input, unsigned bytes) {
    std::uint64_t value = 0;
    for (unsigned i = 0; i < bytes; ++i) {
        // get возвращает int, чтобы отличить байт 255 от признака конца файла.
        const auto byte = input.get();
        if (byte == std::char_traits<char>::eof()) {
            throw std::runtime_error("Бинарный файл обрезан");
        }
        // Little-endian. Первый байт идёт в младшие 8 бит, каждый следующий сдвигаем ещё на 8.
        value |= static_cast<std::uint64_t>(byte) << (8 * i);
    }
    return value;
}

void writeUnsigned(std::ostream& output, std::uint64_t value, unsigned bytes) {
    for (unsigned i = 0; i < bytes; ++i) {
        // Маска 0xFF оставляет один младший байт. Затем сдвигаем число к следующему.
        output.put(static_cast<char>(value & 0xFF));
        value >>= 8;
    }
}

void writeFile(const std::filesystem::path& path,
               const std::function<void(std::ostream&)>& write) {
    // Временный файл создаётся рядом с выходным, чтобы заменить его одним rename.
    std::random_device random;
    std::filesystem::path directory;
    do {
        directory = path.parent_path() / (".idx_lst-" + std::to_string(random()));
    // Если такое имя уже занято, выбираем другое, чтобы не задеть чужой временный файл.
    } while (!std::filesystem::create_directory(directory));

    const auto temporary = directory / "data";
    try {
        std::ofstream output(temporary, std::ios::binary);
        output.exceptions(std::ios::badbit | std::ios::failbit);
        write(output);
        output.close();
        // Заменяем исходный файл только после того, как новый целиком записан и закрыт.
        std::filesystem::rename(temporary, path);
    // Если запись не вышла, убираем временные файлы и пробрасываем исходную ошибку.
    } catch (...) {
        std::error_code ignored;
        std::filesystem::remove(temporary, ignored);
        std::filesystem::remove(directory, ignored);
        throw;
    }
    std::error_code ignored;
    std::filesystem::remove(directory, ignored);
}

}  // namespace binary
