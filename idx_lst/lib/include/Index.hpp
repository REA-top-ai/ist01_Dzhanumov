#pragma once

#include "List.hpp"
#include <cstddef>
#include <memory>
#include <vector>

struct SearchResult {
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

    List* list_ = nullptr;
    List* item_ = nullptr;
    std::uint32_t position_ = 0;
    std::uint64_t revision_ = 0;
    std::vector<std::unique_ptr<Index>> nodes_;
    Index* root_ = nullptr;
    // Результат принадлежит индексу и обновляется при следующем поиске.
    SearchResult result_;
};
