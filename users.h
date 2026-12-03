#pragma once
#include "models.h"
#include <filesystem>
#include <vector>

// Авторизация возвращает логин или пустую строку при отмене.
std::string authenticateUser(const std::vector<User>& users);
User createAdministrator();
const User& findUser(const std::vector<User>& users, const std::string& login);
void runUserManagement(std::vector<User>& users, const std::filesystem::path& path,
    std::string& currentLogin);
