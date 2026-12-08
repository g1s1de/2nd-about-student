#include <iostream>
#include "Student.h"
#include "StudentList.h"
#include "TextFile.h"
#include "Exceptions.h"
#include "Input.h"

static void showMenu() {
    std::cout << "\nУЧЁТ УСПЕВАЕМОСТИ СТУДЕНТОВ\n"
              << "\n1. Добавить студента в конец\n"
              << "2. Вставить студента на позицию\n"
              << "3. Редактировать студента\n"
              << "4. Удалить студента\n"
              << "5. Показать всех студентов\n"
              << "6. Упорядочить по возрастанию среднего балла\n"
              << "7. Показать студентов, имеющих хотя бы одну оценку 2\n"
              << "8. Файл: вывести строки с двузначными числами\n"
              << "0. Выход\n";
}

static void editStudent(Student& s) {
    while (true) {
        std::cout << "\nРедактируется: " << s << "\n"
                  << "1. Фамилия и инициалы\n"
                  << "2. Номер группы\n"
                  << "3. Название предмета\n"
                  << "4. Оценку\n"
                  << "5. Добавить предмет\n"
                  << "6. Удалить предмет\n"
                  << "0. Назад\n";
        int c = readInt(std::cin, "Выбор: ", 0, 6);
        if (c == 0) return;
        try {
            if (c == 1) s.setName(readLine(std::cin, "Новые фамилия и инициалы: "));
            else if (c == 2) s.setGroup(readInt(std::cin, "Новый номер группы: ", 1, 99999));
            else if (c == 5) {
                std::string subj = readLine(std::cin, "Предмет: ");
                s.addSubject(subj, readInt(std::cin, "Оценка (2-5): ", 2, 5));
            } else {
                if (s.getCount() == 0) { std::cout << "У студента нет предметов.\n"; continue; }
                int i = readInt(std::cin, "Номер предмета: ", 1, s.getCount()) - 1;
                if (c == 3) s.setSubject(i, readLine(std::cin, "Новое название: "));
                else if (c == 4) s.setMark(i, readInt(std::cin, "Новая оценка (2-5): ", 2, 5));
                else s.removeSubject(i);
            }
        } catch (const AppException& e) {
            std::cout << e.what() << "\n";
        }
    }
}

int main() {
    StudentList list;
    while (true) {
        try {
            showMenu();
            int choice = readInt(std::cin, "Выбор: ", 0, 8);
            if (choice == 0) break;

            if (choice == 1) {
                Student s;
                std::cin >> s;
                list.add(s);
            } else if (choice == 2) {
                Student s;
                std::cin >> s;
                int pos = readInt(std::cin, "Позиция (1.." + std::to_string(list.getSize() + 1) + "): ",
                                  1, list.getSize() + 1);
                list.insert(pos - 1, s);
            } else if (choice == 3) {
                if (list.getSize() == 0) { std::cout << "Список пуст.\n"; continue; }
                list.printAll();
                int n = readInt(std::cin, "Номер записи: ", 1, list.getSize());
                editStudent(list[n - 1]);
            } else if (choice == 4) {
                if (list.getSize() == 0) { std::cout << "Список пуст.\n"; continue; }
                list.printAll();
                int n = readInt(std::cin, "Номер записи для удаления: ", 1, list.getSize());
                list.remove(n - 1);
            } else if (choice == 5) {
                list.printAll();
            } else if (choice == 6) {
                list.sortByAverage();
                std::cout << "Список упорядочен.\n";
            } else if (choice == 7) {
                if (list.printWithMark(2) == 0)
                    std::cout << "Студентов с оценкой 2 нет.\n";
            } else if (choice == 8) {
                TextFile f(readLine(std::cin, "Имя файла: "));
                if (f.printLinesWithTwoDigitNumbers() == 0)
                    std::cout << "Строк с двузначными числами нет.\n";
            }
        } catch (const AppException& e) {
            std::cout << e.what() << "\n";
            if (std::cin.eof()) break;
        }
    }
    std::cout << "Завершение работы.\n";
    return 0;
}
