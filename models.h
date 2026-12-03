#pragma once

#include <string>

// Сведения об одном абоненте оператора сотовой связи.
struct Subscriber
{
    std::string fullName;
    std::string phone;
    int connectionYear = 0;
    std::string tariff;
};

// Учетная запись для входа в программу. Роль 1 — администратор, 0 — пользователь.
struct User
{
    std::string login;
    std::string password;
    int role = 0;
};
