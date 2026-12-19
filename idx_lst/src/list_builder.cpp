#include "Cli.hpp"
#include "List.hpp"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Использование: list_builder <файл списка> [целые числа...]\n";
        return 1;
    }
    return runCommand([&] {
        List list;
        // argv[0] — имя программы, argv[1] — куда сохранить список. Числа идут с argv[2].
        for (int i = 2; i < argc; ++i) {
            list.add(parseNumber(argv[i]));
        }
        list.serialize(argv[1]);
        std::cout << "Записано чисел: " << list.size() << '\n';
    });
}
