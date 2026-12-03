#pragma once
#include <string>

// базовый класс исключений
class AppException {
protected:
    std::string message;
public:
    AppException(const std::string& msg);
    virtual ~AppException();
    virtual std::string what() const;
};

// неверный индекс (позиция)
class IndexException : public AppException {
public:
    IndexException(const std::string& msg);
};

// неверные данные
class InputException : public AppException {
public:
    InputException(const std::string& msg);
};

// ошибка работы с файлом
class FileException : public AppException {
public:
    FileException(const std::string& msg);
};
