#pragma once
#include <iostream>
#include <string>

// студент
class Student {
private:
    std::string name;       // ФИО
    int group;              // номер группы
    int count;              // количество предметов
    std::string* subjects;  // названия предметов
    int* marks;             // оценки

public:
    Student();
    Student(const std::string& name, int group, int count,
            const std::string* subjects, const int* marks);
    Student(const Student& other);
    ~Student();

    Student& operator=(const Student& other);

    // get / set
    std::string getName() const;
    int getGroup() const;
    int getCount() const;
    std::string getSubject(int i) const;
    int getMark(int i) const;
    void setName(const std::string& n);
    void setGroup(int g);
    void setSubject(int i, const std::string& s);
    void setMark(int i, int m);

    // работа со списком предметов
    void addSubject(const std::string& s, int m);
    void removeSubject(int i);

    double average() const;
    bool hasMark(int m) const;

    friend std::istream& operator>>(std::istream& is, Student& s);
    friend std::ostream& operator<<(std::ostream& os, const Student& s);
};
