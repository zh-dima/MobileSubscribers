#pragma once
#include "models.h"
#include <string>
#include <vector>

// Проверяет логин и пароль; при успехе записывает найденную учетную запись в currentUser.
bool authorize(const std::vector<User>& users, User& currentUser);
// Запрашивает логин и пароль первого администратора.
bool createAdministrator(User& administrator);
// Проверяет уникальность логина, пропуская excludedIndex; -1 — проверять все записи.
bool isLoginUnique(const std::vector<User>& users, const std::string& login, int excludedIndex);
// Выводит логины и роли учетных записей.
void showUsers(const std::vector<User>& users);
// Добавляет учетную запись и сохраняет изменения.
void addUser(std::vector<User>& users);
// Редактирует запись и при необходимости обновляет currentUser.
void editUser(std::vector<User>& users, User& currentUser);
// Удаляет запись после подтверждения; собственную запись удалить нельзя.
void deleteUser(std::vector<User>& users, const User& currentUser);
// Обрабатывает пункты меню управления учетными записями.
void runUserManagement(std::vector<User>& users, User& currentUser);
