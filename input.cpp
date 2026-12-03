#include "input.h"
#include "constants.h"
#include <algorithm>
#include <charconv>
#include <chrono>
#include <ctime>
#include <iostream>

std::string readLine(const std::string& prompt)
{
    std::cout << prompt << std::flush;
    std::string value;
    if (!std::getline(std::cin, value)) throw InputClosed{};
    const auto first = value.find_first_not_of(" \t\r");
    if (first == std::string::npos) return {};
    return value.substr(first, value.find_last_not_of(" \t\r") - first + 1);
}

int readNumber(const std::string& prompt, int minimum, int maximum)
{
    while (true)
    {
        const auto text = readLine(prompt);
        int value = 0;
        const auto result = std::from_chars(text.data(), text.data() + text.size(), value);
        if (result.ec == std::errc{} && result.ptr == text.data() + text.size()
            && value >= minimum && value <= maximum) return value;
        std::cout << constants::INVALID_NUMBER;
    }
}

bool isValidField(const std::string& value)
{
    return !value.empty() && value.size() <= constants::MAX_FIELD_LENGTH
        && value.find_first_not_of(' ') != std::string::npos
        && std::none_of(value.begin(), value.end(), [](unsigned char ch)
        { return ch < ' ' || ch == 127; });
}

bool readField(const std::string& prompt, std::string& value)
{
    while (true)
    {
        value = readLine(prompt);
        if (value == constants::CANCEL) return false;
        if (isValidField(value)) return true;
        std::cout << constants::INVALID_FIELD;
    }
}

int getCurrentYear()
{
    const auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    return std::localtime(&now)->tm_year + 1900;
}

bool isValidYear(int year)
{
    return year >= constants::MIN_YEAR && year <= getCurrentYear();
}

bool readYear(const std::string& prompt, int& year)
{
    year = readNumber(prompt, 0, getCurrentYear());
    return year != 0;
}

bool isValidPhone(const std::string& phone)
{
    if (phone.empty()) return false;
    const std::size_t start = phone.front() == '+' ? 1 : 0;
    const auto digits = phone.size() - start;
    return digits >= constants::MIN_PHONE_DIGITS && digits <= constants::MAX_PHONE_DIGITS
        && std::all_of(phone.begin() + start, phone.end(), [](char ch)
        { return ch >= '0' && ch <= '9'; });
}
