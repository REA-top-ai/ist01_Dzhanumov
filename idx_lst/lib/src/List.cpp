#include "List.hpp"
#include "BinaryIO.hpp"

#include <limits>
#include <stdexcept>

List::List(int value, List* owner) : value_(value), owner_(owner) {}

List::List(const std::filesystem::path& path) : List() {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw std::runtime_error("Не удалось открыть список " + path.string());
    }
    // В файле сначала метка LST1, потом число элементов и по 4 байта на каждое число.
    binary::expectMagic(input, "LST1");
    const auto count = binary::readUnsigned(input, 4);
    if (count > static_cast<std::uint64_t>(std::numeric_limits<int>::max())) {
        throw std::runtime_error("Слишком много элементов в списке");
    }
    binary::expectSize(input, count * 4);
    for (std::uint64_t i = 0; i < count; ++i) {
        // Читаем сырые биты и трактуем их как число со знаком, иначе потеряем минус.
        add(static_cast<std::int32_t>(binary::readUnsigned(input, 4)));
    }
}

List::~List() {
    while (head != nullptr) {
        auto* node = head;
        // Запоминаем следующий адрес до delete. После delete читать поля узла уже нельзя.
        head = node->next;
        delete node;
    }
}

void List::requireContainer() const {
    if (owner_ != nullptr) {
        throw std::logic_error("Операция доступна только для всего списка");
    }
}

bool List::owns(const List* node) const {
    return node != nullptr && node->owner_ == this;
}

int List::value() const {
    if (owner_ == nullptr) {
        throw std::logic_error("Выберите узел списка, чтобы получить его значение");
    }
    return value_;
}

void List::add(int value) {
    requireContainer();
    if (count_ == std::numeric_limits<int>::max()) {
        throw std::length_error("Список уже достиг максимального размера");
    }
    // this — адрес списка, который будет владеть новым узлом.
    auto* node = new List(value, this);
    node->previous = tail;
    // У первого узла нет соседа слева, он сразу станет и head, и tail.
    if (tail == nullptr) {
        head = node;
    } else {
        tail->next = node;
    }
    tail = node;
    ++count_;
    // После изменения списка старая версия индекса больше не годится.
    ++revision_;
}

void List::remove(List* node) {
    requireContainer();
    if (!owns(node)) {
        throw std::invalid_argument("Узел не принадлежит этому списку");
    }
    // Соединяем соседей в обход узла. На концах списка вместо соседа меняем head или tail.
    if (node->previous != nullptr) {
        node->previous->next = node->next;
    } else {
        head = node->next;
    }
    if (node->next != nullptr) {
        node->next->previous = node->previous;
    } else {
        tail = node->previous;
    }
    // Ссылки на этот узел уже убраны из цепочки, теперь освобождаем память.
    delete node;
    --count_;
    ++revision_;
}

int List::size() const {
    requireContainer();
    return count_;
}

void List::serialize(const std::filesystem::path& path) const {
    requireContainer();
    binary::writeFile(path, [this](std::ostream& output) {
        output.write("LST1", 4);
        binary::writeUnsigned(output, count_, 4);
        for (auto* node = head; node != nullptr; node = node->next) {
            // В файл идут биты числа, в том числе отрицательного. Адрес узла туда не пишем.
            binary::writeUnsigned(output, static_cast<std::uint32_t>(node->value_), 4);
        }
    });
}
