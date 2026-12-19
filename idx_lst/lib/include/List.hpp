#pragma once

#include <cstdint>
#include <filesystem>

class Index;

class List {
public:
    List() = default;
    explicit List(const std::filesystem::path& path);
    ~List();

    // Копия получила бы те же адреса узлов. Тогда оба списка попытались бы их удалить.
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    // head и tail нужны самому списку. next и previous связывают узлы между собой.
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
    // У контейнера owner_ пустой. У узла он указывает на список, которому тот принадлежит.
    List* owner_ = nullptr;
    std::uint64_t revision_ = 0;
};
