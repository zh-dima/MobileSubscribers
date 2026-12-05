#pragma once
#include <string>

// Удаляет пробелы по краям строки.
std::string trimSpaces(const std::string& text);
// Выводит приглашение и читает строку целиком.
std::string readLine(const std::string& prompt);
// Проверяет целое число без посторонних символов.
bool isInteger(const std::string& text, int& number);
// Повторяет ввод, пока число не попадет в указанный диапазон.
int readNumber(const std::string& prompt, int minimum, int maximum);
// Читает обязательное поле; false означает отмену или завершение ввода.
bool readField(const std::string& prompt, std::string& value);
// Читает год подключения; 0 отменяет операцию.
bool readYear(const std::string& prompt, int& year);
// Проверяет длину строки и отсутствие управляющих символов.
bool isValidField(const std::string& value);
// Проверяет количество цифр телефона и необязательный плюс в начале.
bool isValidPhone(const std::string& phone);
// Проверяет год: от 1 до текущего календарного года.
bool isValidYear(int year);
// Получает текущий год из системной даты.
int getCurrentYear();
