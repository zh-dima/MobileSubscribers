#pragma once
#include <string>

std::string trimSpaces(const std::string& text);
std::string readLine(const std::string& prompt);
bool isInteger(const std::string& text, int& number);
int readNumber(const std::string& prompt, int minimum, int maximum);
bool readField(const std::string& prompt, std::string& value);
bool readYear(const std::string& prompt, int& year);
bool isValidField(const std::string& value);
bool isValidPhone(const std::string& phone);
bool isValidYear(int year);
int getCurrentYear();
