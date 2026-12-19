#include "Cli.hpp"
#include "List.hpp"

#include <unordered_set>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Использование: deduplicate_list <файл списка>\n";
        return 1;
    }
    return runCommand([&] {
        List list(argv[1]);
        std::unordered_set<int> seen;
        int removed = 0;
        for (auto* node = list.head; node != nullptr;) {
            // Если удалим текущий узел, продолжим обход с заранее сохранённого адреса.
            auto* next = node->next;
            // У insert поле second равно false при повторе. Первое вхождение остаётся на месте.
            if (!seen.insert(node->value()).second) {
                list.remove(node);
                ++removed;
            }
            node = next;
        }
        // Если список поменялся, старый индекс для этого файла придётся построить заново.
        if (removed > 0) {
            list.serialize(argv[1]);
        }
        std::cout << "Удалено дубликатов: " << removed << '\n';
    });
}
