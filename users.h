#pragma once
#include "models.h"
#include <string>
#include <vector>

bool authorize(const std::vector<User>& users, User& currentUser);
bool createAdministrator(User& administrator);
bool isLoginUnique(const std::vector<User>& users, const std::string& login, int excludedIndex);
void showUsers(const std::vector<User>& users);
void addUser(std::vector<User>& users);
void editUser(std::vector<User>& users, User& currentUser);
void deleteUser(std::vector<User>& users, const User& currentUser);
void runUserManagement(std::vector<User>& users, User& currentUser);
