#pragma once
#include <iostream>
#include <string>

// ввод непустой строки с приглашением
std::string readLine(std::istream& is, const std::string& prompt);
// ввод целого числа в диапазоне [min, max] с повтором при ошибке
int readInt(std::istream& is, const std::string& prompt, int min, int max);
