#include "TextFile.h"
#include "Exceptions.h"
#include <fstream>
#include <iostream>
#include <sstream>

TextFile::TextFile() : filename("") {
    std::cout << "[TextFile] Вызван конструктор без параметров\n";
}
TextFile::TextFile(const std::string& f) : filename(f) {
    std::cout << "[TextFile] Вызван конструктор с параметрами\n";
}
TextFile::TextFile(const TextFile& o) : filename(o.filename) {
    std::cout << "[TextFile] Вызван конструктор копирования\n";
}
TextFile::~TextFile() {
    std::cout << "[TextFile] Вызван деструктор\n";
}

std::string TextFile::getFilename() const { return filename; }
void TextFile::setFilename(const std::string& f) { filename = f; }

// ф-ия: есть ли в строке 2-узначное число
static bool hasTwoDigitNumber(const std::string& line) {
    std::istringstream ss(line);   // строковый поток
    char c;
    int run = 0;
    while (ss.get(c)) {
        if (c >= '0' && c <= '9') {
            run++;
        } else {
            if (run == 2) return true;
            run = 0;
        }
    }
    return run == 2;
}

int TextFile::printLinesWithTwoDigitNumbers() const {
    std::ifstream in(filename);    // файловый поток
    if (!in.is_open())
        throw FileException("не удалось открыть файл \"" + filename + "\"");
    std::string line;
    int found = 0;
    while (std::getline(in, line)) {
        if (hasTwoDigitNumber(line)) {
            std::cout << line << "\n";
            found++;
        }
    }
    return found;
}
