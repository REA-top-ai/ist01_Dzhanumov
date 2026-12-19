#include "Index.hpp"
#include "BinaryIO.hpp"

#include <algorithm>
#include <stdexcept>
#include <unordered_set>

namespace {

std::uint64_t fingerprint(const List& list) {
    // FNV-1a для чисел списка в их исходном порядке.
    std::uint64_t hash = 14695981039346656037ull;
    for (auto* node = list.head; node != nullptr; node = node->next) {
        auto value = static_cast<std::uint32_t>(node->value());
        for (int i = 0; i < 4; ++i) {
            hash = (hash ^ (value & 0xFF)) * 1099511628211ull;
            value >>= 8;
        }
    }
    return hash;
}

}  // namespace

Index::Index(List* item, std::uint32_t position) : item_(item), position_(position) {}

Index::Index(List* list) : list_(list) {
    requireContainer();
    rebuild();
}

Index::Index(const std::filesystem::path& path, List* list) : list_(list) {
    requireContainer();
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Не удалось открыть индекс " + path.string());
    }
    binary::expectMagic(input, "IDX1");
    const auto listSize = binary::readUnsigned(input, 4);
    // Одного размера мало. Контрольная сумма помогает заметить изменения чисел или их порядка.
    const auto checksum = binary::readUnsigned(input, 8);
    const auto entries = binary::readUnsigned(input, 4);
    if (listSize != static_cast<std::uint64_t>(list_->size()) ||
        checksum != fingerprint(*list_) || entries > listSize) {
        throw std::runtime_error("Индекс не соответствует списку. Постройте индекс заново");
    }
    binary::expectSize(input, entries * 4);

    // По номеру элемента хотим сразу получить адрес. Вектор избавляет от обхода списка для каждого номера.
    std::vector<List*> items;
    std::unordered_set<int> distinct;
    for (auto* item = list_->head; item != nullptr; item = item->next) {
        items.push_back(item);
        distinct.insert(item->value());
    }
    if (entries != distinct.size()) {
        throw std::runtime_error("Индекс содержит не все значения списка");
    }

    nodes_.reserve(entries);
    for (std::uint64_t i = 0; i < entries; ++i) {
        const auto position = binary::readUnsigned(input, 4);
        if (position >= items.size()) {
            throw std::runtime_error("Позиция в индексе выходит за пределы списка");
        }
        auto* item = items[position];
        // На диске ключи уже отсортированы и идут без повторов. Проверяем это при чтении.
        if (!nodes_.empty() && nodes_.back()->item_->value() >= item->value()) {
            throw std::runtime_error("Ключи индекса должны строго возрастать");
        }
        nodes_.push_back(std::unique_ptr<Index>(new Index(item, position)));
    }
    revision_ = list_->revision_;
    rebalance();
}

void Index::requireContainer() const {
    if (list_ == nullptr) {
        throw std::invalid_argument("Нужен список для построения индекса");
    }
    list_->requireContainer();
}

void Index::requireCurrent() const {
    requireContainer();
    // Если узел уже удалили из списка, указатель в дереве мог остаться без объекта.
    if (revision_ != list_->revision_) {
        throw std::logic_error("Список изменился. Обновите индекс перед использованием");
    }
}

void Index::rebuild() {
    struct Entry {
        List* item;
        std::uint32_t position;
    };
    std::vector<Entry> entries;
    std::unordered_set<int> seen;
    std::uint32_t position = 0;
    for (auto* item = list_->head; item != nullptr; item = item->next, ++position) {
        // Один ключ на каждое число. При повторе оставляем ссылку на первое вхождение.
        if (seen.insert(item->value()).second) {
            entries.push_back({item, position});
        }
    }
    // Сортируем будущие ключи дерева. Сам список остаётся в исходном порядке.
    std::sort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) {
        return a.item->value() < b.item->value();
    });

    std::vector<std::unique_ptr<Index>> nodes;
    nodes.reserve(entries.size());
    for (const auto& entry : entries) {
        nodes.push_back(std::unique_ptr<Index>(new Index(entry.item, entry.position)));
    }
    // Старые узлы освобождаются при выходе из функции, новые уже принадлежат индексу.
    nodes_.swap(nodes);
    revision_ = list_->revision_;
    result_ = {};
    rebalance();
}

const Index* Index::root() const {
    requireCurrent();
    return root_;
}

void Index::add(List* node) {
    requireContainer();
    if (!list_->owns(node)) {
        throw std::invalid_argument("Узел не принадлежит индексируемому списку");
    }
    // Индекс уже содержит ключи текущего списка. После изменений обновляем их и позиции.
    if (revision_ != list_->revision_) {
        rebuild();
    }
}

Index* Index::buildTree(std::size_t begin, std::size_t end) {
    if (begin == end) {
        return nullptr;
    }
    // В отрезке [begin, end) берём середину корнем, половины уйдут в две ветки.
    const auto middle = begin + (end - begin) / 2;
    auto* node = nodes_[middle].get();
    node->left = buildTree(begin, middle);
    node->right = buildTree(middle + 1, end);
    return node;
}

void Index::rebalance() {
    requireCurrent();
    root_ = buildTree(0, nodes_.size());
}

const Index* Index::neighbor(int value, bool smaller) const {
    const Index* candidate = nullptr;
    for (auto* node = root_; node != nullptr;) {
        const int key = node->item_->value();
        // Нашли число меньше нужного. Идём правее, вдруг там есть большее, но всё ещё меньше цели.
        if (smaller && key < value) {
            candidate = node;
            node = node->right;
        // Для большего соседа всё наоборот. Ищем число поменьше в левой ветке.
        } else if (!smaller && key > value) {
            candidate = node;
            node = node->left;
        } else {
            node = smaller ? node->left : node->right;
        }
    }
    return candidate;
}

SearchResult* Index::search(int value) {
    requireCurrent();
    // Обнуляем указатели прошлого поиска, чтобы не выдать старое совпадение.
    result_ = {};
    for (auto* node = root_; node != nullptr;) {
        const int key = node->item_->value();
        if (key == value) {
            result_.exact = node->item_;
            return &result_;
        }
        // Все меньшие ключи слева, все большие справа. Вторая ветка нам уже не нужна.
        node = value < key ? node->left : node->right;
    }

    const auto* lower = neighbor(value, true);
    const auto* upper = neighbor(value, false);
    const auto closest = [value](const Index* lower, const Index* upper) {
        if (lower == nullptr) return upper;
        if (upper == nullptr) return lower;
        // Вычитаем в 64 битах. Расстояние между INT_MIN и INT_MAX не влезает в int.
        const auto lowerDistance = static_cast<std::int64_t>(value) - lower->item_->value();
        const auto upperDistance = static_cast<std::int64_t>(upper->item_->value()) - value;
        // Если расстояния одинаковые, первым будет меньшее число.
        return lowerDistance <= upperDistance ? lower : upper;
    };

    const auto* first = closest(lower, upper);
    if (first != nullptr) {
        result_.nearest = first->item_;
        // Заменяем только выбранного соседа. Два ближайших числа могут быть с одной стороны.
        if (first == lower) {
            lower = neighbor(first->item_->value(), true);
        } else {
            upper = neighbor(first->item_->value(), false);
        }
        if (const auto* second = closest(lower, upper)) {
            result_.secondNearest = second->item_;
        }
    }
    return &result_;
}

void Index::serialize(const std::filesystem::path& path) const {
    requireCurrent();
    binary::writeFile(path, [this](std::ostream& output) {
        // После метки идут размер списка, контрольная сумма и число ключей.
        output.write("IDX1", 4);
        binary::writeUnsigned(output, list_->size(), 4);
        binary::writeUnsigned(output, fingerprint(*list_), 8);
        binary::writeUnsigned(output, nodes_.size(), 4);
        // Пишем номера узлов списка в порядке их значений. Дерево соберём из них при загрузке.
        for (const auto& node : nodes_) {
            binary::writeUnsigned(output, node->position_, 4);
        }
    });
}
