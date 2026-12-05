#pragma once

#include <string>

// Сведения об одном абоненте сотовой связи.
struct Subscriber
{
    std::string surname;
    std::string name;
    std::string patronymic;
    std::string phone;
    int connectionYear = 0;
    std::string tariff;
};

// Учетная запись: роль 1 — администратор, 0 — пользователь.
struct User
{
    std::string login;
    std::string password;
    int role = 0;
};
