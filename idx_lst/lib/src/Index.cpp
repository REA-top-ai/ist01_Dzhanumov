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
    const auto checksum = binary::readUnsigned(input, 8);
    const auto entries = binary::readUnsigned(input, 4);
    if (listSize != static_cast<std::uint64_t>(list_->size()) ||
        checksum != fingerprint(*list_) || entries > listSize) {
        throw std::runtime_error("Индекс не соответствует списку. Постройте индекс заново");
    }
    binary::expectSize(input, entries * 4);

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
        if (seen.insert(item->value()).second) {
            entries.push_back({item, position});
        }
    }
    std::sort(entries.begin(), entries.end(), [](const Entry& a, const Entry& b) {
        return a.item->value() < b.item->value();
    });

    std::vector<std::unique_ptr<Index>> nodes;
    nodes.reserve(entries.size());
    for (const auto& entry : entries) {
        nodes.push_back(std::unique_ptr<Index>(new Index(entry.item, entry.position)));
    }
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
        if (smaller && key < value) {
            candidate = node;
            node = node->right;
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
    result_ = {};
    for (auto* node = root_; node != nullptr;) {
        const int key = node->item_->value();
        if (key == value) {
            result_.exact = node->item_;
            return &result_;
        }
        node = value < key ? node->left : node->right;
    }

    const auto* lower = neighbor(value, true);
    const auto* upper = neighbor(value, false);
    const auto closest = [value](const Index* lower, const Index* upper) {
        if (lower == nullptr) return upper;
        if (upper == nullptr) return lower;
        const auto lowerDistance = static_cast<std::int64_t>(value) - lower->item_->value();
        const auto upperDistance = static_cast<std::int64_t>(upper->item_->value()) - value;
        return lowerDistance <= upperDistance ? lower : upper;
    };

    const auto* first = closest(lower, upper);
    if (first != nullptr) {
        result_.nearest = first->item_;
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
        output.write("IDX1", 4);
        binary::writeUnsigned(output, list_->size(), 4);
        binary::writeUnsigned(output, fingerprint(*list_), 8);
        binary::writeUnsigned(output, nodes_.size(), 4);
        for (const auto& node : nodes_) {
            binary::writeUnsigned(output, node->position_, 4);
        }
    });
}
