#pragma once
#include <string>

// работа с файлом
class TextFile {
private:
    std::string filename;

public:
    TextFile();
    TextFile(const std::string& filename);
    TextFile(const TextFile& other);
    ~TextFile();

    std::string getFilename() const;
    void setFilename(const std::string& f);

    // вывод строк с 2-узначными числами (возвращает кол-во)
    int printLinesWithTwoDigitNumbers() const;
};
