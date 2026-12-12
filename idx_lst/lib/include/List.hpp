#pragma once

#include <cstdint>
#include <filesystem>

class Index;

class List {
public:
    List() = default;
    explicit List(const std::filesystem::path& path);
    ~List();

    List(const List&) = delete;
    List& operator=(const List&) = delete;

    List* head = nullptr;
    List* tail = nullptr;
    List* next = nullptr;
    List* previous = nullptr;

    int value() const;
    void add(int value);
    void remove(List* node);
    int size() const;
    void serialize(const std::filesystem::path& path) const;

private:
    friend class Index;

    List(int value, List* owner);
    bool owns(const List* node) const;
    void requireContainer() const;

    int value_ = 0;
    int count_ = 0;
    List* owner_ = nullptr;
    std::uint64_t revision_ = 0;
};
