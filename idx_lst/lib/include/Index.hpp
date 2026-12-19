#pragma once

#include "List.hpp"
#include <cstddef>
#include <memory>
#include <vector>

struct SearchResult {
    // При точном совпадении заполняем exact, иначе заполняем до двух ближайших.
    const List* exact = nullptr;
    const List* nearest = nullptr;
    const List* secondNearest = nullptr;
};

class Index {
public:
    explicit Index(List* list);
    Index(const std::filesystem::path& path, List* list);
    ~Index() = default;

    Index(const Index&) = delete;
    Index& operator=(const Index&) = delete;

    Index* left = nullptr;
    Index* right = nullptr;

    const Index* root() const;
    void add(List* node);
    SearchResult* search(int value);
    void rebalance();
    void serialize(const std::filesystem::path& path) const;

private:
    Index(List* item, std::uint32_t position);

    void rebuild();
    void requireContainer() const;
    void requireCurrent() const;
    Index* buildTree(std::size_t begin, std::size_t end);
    const Index* neighbor(int value, bool smaller) const;

    // Список должен жить дольше индекса. В узлах дерева храним указатели на его элементы.
    List* list_ = nullptr;
    List* item_ = nullptr;
    // Это номер элемента в исходном списке, с нуля. Его можно записать в файл.
    std::uint32_t position_ = 0;
    std::uint64_t revision_ = 0;
    // unique_ptr владеют узлами. left, right и root_ только на них указывают.
    std::vector<std::unique_ptr<Index>> nodes_;
    Index* root_ = nullptr;
    // Результат принадлежит индексу и обновляется при следующем поиске.
    SearchResult result_;
};
