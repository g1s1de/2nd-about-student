#include "Student.h"
#include "Exceptions.h"
#include "Input.h"
#include <iomanip>

static void checkMark(int m) {
    if (m < 2 || m > 5)
        throw InputException("оценка должна быть от 2 до 5, получено " + std::to_string(m));
}
static void checkGroup(int g) {
    if (g <= 0)
        throw InputException("номер группы должен быть положительным, получено " + std::to_string(g));
}

Student::Student() : name(""), group(0), count(0), subjects(nullptr), marks(nullptr) {
    std::cout << "[Student] Вызван конструктор без параметров\n";
}

Student::Student(const std::string& n, int g, int c, const std::string* subj, const int* m)
    : name(n), group(g), count(c), subjects(nullptr), marks(nullptr) {
    checkGroup(g);
    if (c < 0) throw InputException("количество предметов не может быть отрицательным");
    for (int i = 0; i < c; i++) checkMark(m[i]);
    if (c > 0) {
        subjects = new std::string[c];
        marks = new int[c];
        for (int i = 0; i < c; i++) { subjects[i] = subj[i]; marks[i] = m[i]; }
    }
    std::cout << "[Student] Вызван конструктор с параметрами\n";
}

Student::Student(const Student& o)
    : name(o.name), group(o.group), count(o.count), subjects(nullptr), marks(nullptr) {
    if (count > 0) {
        subjects = new std::string[count];
        marks = new int[count];
        for (int i = 0; i < count; i++) { subjects[i] = o.subjects[i]; marks[i] = o.marks[i]; }
    }
    std::cout << "[Student] Вызван конструктор копирования\n";
}

Student::~Student() {
    std::cout << "[Student] Вызван деструктор\n";
    delete[] subjects;
    delete[] marks;
}

Student& Student::operator=(const Student& o) {
    if (this == &o) return *this;
    delete[] subjects;
    delete[] marks;
    subjects = nullptr;
    marks = nullptr;
    name = o.name;
    group = o.group;
    count = o.count;
    if (count > 0) {
        subjects = new std::string[count];
        marks = new int[count];
        for (int i = 0; i < count; i++) { subjects[i] = o.subjects[i]; marks[i] = o.marks[i]; }
    }
    return *this;
}

std::string Student::getName() const { return name; }
int Student::getGroup() const { return group; }
int Student::getCount() const { return count; }

std::string Student::getSubject(int i) const {
    if (i < 0 || i >= count) throw IndexException("нет предмета с номером " + std::to_string(i + 1));
    return subjects[i];
}
int Student::getMark(int i) const {
    if (i < 0 || i >= count) throw IndexException("нет предмета с номером " + std::to_string(i + 1));
    return marks[i];
}

void Student::setName(const std::string& n) { name = n; }
void Student::setGroup(int g) { checkGroup(g); group = g; }
void Student::setSubject(int i, const std::string& s) {
    if (i < 0 || i >= count) throw IndexException("нет предмета с номером " + std::to_string(i + 1));
    subjects[i] = s;
}
void Student::setMark(int i, int m) {
    if (i < 0 || i >= count) throw IndexException("нет предмета с номером " + std::to_string(i + 1));
    checkMark(m);
    marks[i] = m;
}

void Student::addSubject(const std::string& s, int m) {
    checkMark(m);
    std::string* ns = new std::string[count + 1];
    int* nm = new int[count + 1];
    for (int i = 0; i < count; i++) { ns[i] = subjects[i]; nm[i] = marks[i]; }
    ns[count] = s;
    nm[count] = m;
    delete[] subjects;
    delete[] marks;
    subjects = ns;
    marks = nm;
    count++;
}

void Student::removeSubject(int i) {
    if (i < 0 || i >= count) throw IndexException("нет предмета с номером " + std::to_string(i + 1));
    if (count == 1) {
        delete[] subjects;
        delete[] marks;
        subjects = nullptr;
        marks = nullptr;
        count = 0;
        return;
    }
    std::string* ns = new std::string[count - 1];
    int* nm = new int[count - 1];
    for (int k = 0, j = 0; k < count; k++) {
        if (k == i) continue;
        ns[j] = subjects[k];
        nm[j] = marks[k];
        j++;
    }
    delete[] subjects;
    delete[] marks;
    subjects = ns;
    marks = nm;
    count--;
}

double Student::average() const {
    if (count == 0) return 0.0;
    int sum = 0;
    for (int i = 0; i < count; i++) sum += marks[i];
    return static_cast<double>(sum) / count;
}

bool Student::hasMark(int m) const {
    for (int i = 0; i < count; i++)
        if (marks[i] == m) return true;
    return false;
}

// Вставка: ввод студента с клавиатуры
std::istream& operator>>(std::istream& is, Student& s) {
    Student tmp;
    tmp.setName(readLine(is, "Фамилия и инициалы: "));
    tmp.setGroup(readInt(is, "Номер группы: ", 1, 99999));
    int n = readInt(is, "Количество предметов: ", 0, 50);
    for (int i = 0; i < n; i++) {
        std::string subj = readLine(is, "  Предмет " + std::to_string(i + 1) + ": ");
        int m = readInt(is, "  Оценка (2-5): ", 2, 5);
        tmp.addSubject(subj, m);
    }
    s = tmp;
    return is;
}

// Извлечение: вывод студента
std::ostream& operator<<(std::ostream& os, const Student& s) {
    os << s.name << ", группа " << s.group << ", оценки: ";
    if (s.count == 0) os << "нет";
    for (int i = 0; i < s.count; i++) {
        if (i > 0) os << "; ";
        os << s.subjects[i] << "=" << s.marks[i];
    }
    os << ", средний балл: " << std::fixed << std::setprecision(2) << s.average();
    return os;
}
