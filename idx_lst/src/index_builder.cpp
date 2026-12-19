#include "Cli.hpp"
#include "Index.hpp"

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Использование: index_builder <файл списка> <файл индекса>\n";
        return 1;
    }
    return runCommand([&] {
        const std::filesystem::path listPath = argv[1];
        const std::filesystem::path indexPath = argv[2];
        List list(listPath);
        // Разные пути могут вести к одному файлу. Проверяем это, чтобы индекс не затёр список.
        if (std::filesystem::exists(indexPath) &&
            std::filesystem::equivalent(listPath, indexPath)) {
            throw std::invalid_argument("Для индекса нужен отдельный файл");
        }
        Index index(&list);
        index.serialize(indexPath);
        std::cout << "Индекс сохранён: " << indexPath.string() << '\n';
    });
}
