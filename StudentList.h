#pragma once
#include "Student.h"

// динамический список студентов
class StudentList {
private:
    Student** items;
    int size;

public:
    StudentList();
    StudentList(const StudentList& other);
    ~StudentList();

    StudentList& operator=(const StudentList& other);
    Student& operator[](int i);
    const Student& operator[](int i) const;

    int getSize() const;
    void add(const Student& s);                // добавление в конец
    void insert(int pos, const Student& s);    // добавление на конкретную позицию
    void remove(int pos);
    void sortByAverage();                      // сортировка по возрастанию ср. балла
    void printAll() const;
    int printWithMark(int mark) const;         // вывод студентов с оценкой mark (2-ойкой)
};
