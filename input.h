#pragma once
#include <string>

// Чтение и проверка консольного ввода. false означает отмену поля.
struct InputClosed {};
std::string readLine(const std::string& prompt);
int readNumber(const std::string& prompt, int minimum, int maximum);
bool readField(const std::string& prompt, std::string& value);
bool readYear(const std::string& prompt, int& year);
bool isValidField(const std::string& value);
bool isValidPhone(const std::string& phone);
bool isValidYear(int year);
int getCurrentYear();
