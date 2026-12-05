#include "StudentList.h"
#include "Exceptions.h"

StudentList::StudentList() : items(nullptr), size(0) {
    std::cout << "[StudentList] Вызван конструктор без параметров\n";
}

StudentList::StudentList(const StudentList& o) : items(nullptr), size(o.size) {
    if (size > 0) {
        items = new Student*[size];
        for (int i = 0; i < size; i++) items[i] = new Student(*o.items[i]);
    }
    std::cout << "[StudentList] Вызван конструктор копирования\n";
}

StudentList::~StudentList() {
    std::cout << "[StudentList] Вызван деструктор\n";
    for (int i = 0; i < size; i++) delete items[i];
    delete[] items;
}

StudentList& StudentList::operator=(const StudentList& o) {
    if (this == &o) return *this;
    for (int i = 0; i < size; i++) delete items[i];
    delete[] items;
    items = nullptr;
    size = o.size;
    if (size > 0) {
        items = new Student*[size];
        for (int i = 0; i < size; i++) items[i] = new Student(*o.items[i]);
    }
    return *this;
}

Student& StudentList::operator[](int i) {
    if (i < 0 || i >= size) throw IndexException("нет записи с номером " + std::to_string(i + 1));
    return *items[i];
}
const Student& StudentList::operator[](int i) const {
    if (i < 0 || i >= size) throw IndexException("нет записи с номером " + std::to_string(i + 1));
    return *items[i];
}

int StudentList::getSize() const { return size; }

void StudentList::add(const Student& s) { insert(size, s); }

void StudentList::insert(int pos, const Student& s) {
    if (pos < 0 || pos > size)
        throw IndexException("позиция " + std::to_string(pos + 1) + " вне диапазона 1.." + std::to_string(size + 1));
    Student** n = new Student*[size + 1];
    for (int i = 0; i < pos; i++) n[i] = items[i];
    n[pos] = new Student(s);
    for (int i = pos; i < size; i++) n[i + 1] = items[i];
    delete[] items;
    items = n;
    size++;
}

void StudentList::remove(int pos) {
    if (pos < 0 || pos >= size)
        throw IndexException("нет записи с номером " + std::to_string(pos + 1));
    delete items[pos];
    if (size == 1) {
        delete[] items;
        items = nullptr;
        size = 0;
        return;
    }
    Student** n = new Student*[size - 1];
    for (int i = 0, j = 0; i < size; i++) {
        if (i == pos) continue;
        n[j++] = items[i];
    }
    delete[] items;
    items = n;
    size--;
}

void StudentList::sortByAverage() {
    for (int i = 0; i < size - 1; i++)
        for (int j = 0; j < size - 1 - i; j++)
            if (items[j]->average() > items[j + 1]->average()) {
                Student* t = items[j];
                items[j] = items[j + 1];
                items[j + 1] = t;
            }
}

void StudentList::printAll() const {
    if (size == 0) { std::cout << "Список пуст.\n"; return; }
    for (int i = 0; i < size; i++)
        std::cout << (i + 1) << ". " << *items[i] << "\n";
}

int StudentList::printWithMark(int mark) const {
    int found = 0;
    for (int i = 0; i < size; i++)
        if (items[i]->hasMark(mark)) {
            std::cout << items[i]->getName() << ", группа " << items[i]->getGroup() << "\n";
            found++;
        }
    return found;
}
