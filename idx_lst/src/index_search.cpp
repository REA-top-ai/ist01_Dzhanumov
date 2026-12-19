#include "Cli.hpp"
#include "Index.hpp"

int main(int argc, char** argv) {
    if (argc != 4) {
        std::cerr << "Использование: index_search <файл списка> <файл индекса> <число>\n";
        return 1;
    }
    return runCommand([&] {
        const int value = parseNumber(argv[3]);
        List list(argv[1]);
        // Передаём адрес списка. Индекс по номерам из файла найдёт его узлы.
        Index index(argv[2], &list);
        const auto* result = index.search(value);
        if (result->exact != nullptr) {
            std::cout << "Точное совпадение: " << result->exact->value() << '\n';
        } else if (result->nearest != nullptr) {
            std::cout << "Ближайшие значения: " << result->nearest->value();
            if (result->secondNearest != nullptr) {
                std::cout << ' ' << result->secondNearest->value();
            }
            std::cout << '\n';
        } else {
            std::cout << "Список пуст\n";
        }
    });
}
