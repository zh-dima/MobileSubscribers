#include "input.h"
#include "constants.h"
#include <ctime>
#include <iostream>
#include <sstream>

using namespace std;

string trimSpaces(const string& text)
{
    int first = 0;
    int last = static_cast<int>(text.length()) - 1;
    while (first <= last && (text[first] == ' ' || text[first] == '\t')) first++;
    while (last >= first && (text[last] == ' ' || text[last] == '\t' || text[last] == '\r')) last--;
    return text.substr(first, last - first + 1);
}

string readLine(const string& prompt)
{
    cout << prompt;
    string text;
    getline(cin, text);
    return trimSpaces(text);
}

bool isInteger(const string& text, int& number)
{
    istringstream input(text);
    char extra;
    if (!(input >> number)) return false;
    // После числа не должно оставаться посторонних символов, например в "12abc".
    if (input >> extra) return false;
    return true;
}

int readNumber(const string& prompt, int minimum, int maximum)
{
    while (true)
    {
        string text = readLine(prompt);
        // Завершение ввода возвращает из меню.
        if (!cin) return 0;
        int number = 0;
        if (isInteger(text, number) && number >= minimum && number <= maximum)
            return number;
        cout << INVALID_NUMBER;
    }
}

bool isValidField(const string& value)
{
    if (value.empty() || value.length() > MAX_FIELD_LENGTH) return false;
    if (trimSpaces(value).empty()) return false;
    for (int i = 0; i < static_cast<int>(value.length()); i++)
    {
        unsigned char symbol = static_cast<unsigned char>(value[i]);
        if (symbol < ' ' || symbol == 127) return false;
    }
    return true;
}

bool readField(const string& prompt, string& value)
{
    while (true)
    {
        value = readLine(prompt);
        if (!cin || value == CANCEL) return false;
        if (isValidField(value)) return true;
        cout << INVALID_FIELD;
    }
}

int getCurrentYear()
{
    time_t now = time(nullptr);
    tm calendar;
    localtime_s(&calendar, &now);
    // tm_year хранит количество лет с 1900 года.
    return calendar.tm_year + 1900;
}

bool isValidYear(int year)
{
    return year >= MIN_YEAR && year <= getCurrentYear();
}

bool readYear(const string& prompt, int& year)
{
    year = readNumber(prompt, 0, getCurrentYear());
    return year != 0;
}

bool isValidPhone(const string& phone)
{
    int firstDigit = 0;
    if (phone.empty()) return false;
    if (phone[0] == '+') firstDigit = 1;
    int digits = static_cast<int>(phone.length()) - firstDigit;
    if (digits < MIN_PHONE_DIGITS || digits > MAX_PHONE_DIGITS) return false;
    for (int i = firstDigit; i < static_cast<int>(phone.length()); i++)
        if (phone[i] < '0' || phone[i] > '9') return false;
    return true;
}
