#include "Exceptions.h"

AppException::AppException(const std::string& msg) : message(msg) {}
AppException::~AppException() {}
std::string AppException::what() const { return message; }

IndexException::IndexException(const std::string& msg) : AppException("Ошибка индекса: " + msg) {}
InputException::InputException(const std::string& msg) : AppException("Ошибка ввода: " + msg) {}
FileException::FileException(const std::string& msg) : AppException("Ошибка файла: " + msg) {}
