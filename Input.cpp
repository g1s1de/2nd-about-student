#include "Input.h"
#include "Exceptions.h"
#include <sstream>

std::string readLine(std::istream& is, const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(is, line))
            throw InputException("ввод прерван");
        if (!line.empty()) return line;
        std::cout << "Строка не должна быть пустой, повторите ввод.\n";
    }
}

int readInt(std::istream& is, const std::string& prompt, int min, int max) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(is, line))
            throw InputException("ввод прерван");
        std::istringstream ss(line);
        int v;
        char extra;
        if (ss >> v && !(ss >> extra) && v >= min && v <= max) return v;
        std::cout << "Нужно целое число от " << min << " до " << max << ", повторите ввод.\n";
    }
}
