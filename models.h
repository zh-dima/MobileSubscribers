#pragma once

#include <string>

struct Subscriber
{
    std::string surname;
    std::string name;
    std::string patronymic;
    std::string phone;
    int connectionYear = 0;
    std::string tariff;
};

struct User
{
    std::string login;
    std::string password;
    int role = 0;
};
