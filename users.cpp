#include "users.h"
#include "constants.h"
#include "input.h"
#include "storage.h"
#include <iostream>

using namespace std;

void showUsers(const vector<User>& users)
{
    if (users.empty()) cout << EMPTY;
    for (int i = 0; i < static_cast<int>(users.size()); i++)
    {
        cout << i + 1 << ACCOUNT_LOGIN << users[i].login << ACCOUNT_ROLE;
        if (users[i].role == ADMIN_ROLE) cout << ADMIN_LABEL;
        else cout << USER_LABEL;
        cout << '\n';
    }
}

bool readUser(User& user)
{
    if (!readField(LOGIN_PROMPT, user.login)) return false;
    if (!readField(PASSWORD_PROMPT, user.password)) return false;
    user.role = readNumber(ROLE_PROMPT, 0, ROLE_CANCEL);
    return cin.good() && user.role != ROLE_CANCEL;
}

bool isLoginUnique(const vector<User>& users, const string& login, int excludedIndex)
{
    for (int i = 0; i < static_cast<int>(users.size()); i++)
        if (i != excludedIndex && users[i].login == login) return false;
    return true;
}

// Проверяет, является ли выбранная запись единственным администратором.
bool isLastAdministrator(const vector<User>& users, int index)
{
    int count = 0;
    for (int i = 0; i < static_cast<int>(users.size()); i++)
        if (users[i].role == ADMIN_ROLE) count++;
    return users[index].role == ADMIN_ROLE && count == 1;
}

// Обновляет исходный вектор только после успешной записи файла.
bool saveUserChanges(vector<User>& users, const vector<User>& updated)
{
    if (!saveUsers(updated))
    {
        cout << SAVE_ERROR << USERS_FILE << '\n';
        return false;
    }
    users = updated;
    cout << SAVED;
    return true;
}

void addUser(vector<User>& users)
{
    if (users.size() >= MAX_RECORDS) { cout << RECORD_LIMIT; return; }
    User user;
    if (!readUser(user)) { cout << CANCELLED; return; }
    if (!isLoginUnique(users, user.login, -1)) { cout << DUPLICATE_LOGIN; return; }
    // Копия списка для подготовки изменений перед сохранением.
    vector<User> updated = users;
    updated.push_back(user);
    saveUserChanges(users, updated);
}

void editUser(vector<User>& users, User& currentUser)
{
    showUsers(users);
    int number = readNumber(NUMBER_PROMPT, 0, static_cast<int>(users.size()));
    if (number == 0) return;
    // Номера на экране начинаются с 1, индексы вектора — с 0.
    int index = number - 1;
    User user;
    if (!readUser(user)) { cout << CANCELLED; return; }
    if (!isLoginUnique(users, user.login, index)) { cout << DUPLICATE_LOGIN; return; }
    if (isLastAdministrator(users, index) && user.role != ADMIN_ROLE)
    {
        cout << LAST_ADMIN;
        return;
    }
    bool editingSelf = users[index].login == currentUser.login;
    // Копия списка для подготовки изменений перед сохранением.
    vector<User> updated = users;
    updated[index] = user;
    // При изменении собственной записи обновляем также данные текущего пользователя.
    if (saveUserChanges(users, updated) && editingSelf) currentUser = user;
}

void deleteUser(vector<User>& users, const User& currentUser)
{
    showUsers(users);
    int number = readNumber(NUMBER_PROMPT, 0, static_cast<int>(users.size()));
    if (number == 0) return;
    // Номера на экране начинаются с 1, индексы вектора — с 0.
    int index = number - 1;
    if (users[index].login == currentUser.login) { cout << SELF_DELETE; return; }
    if (readNumber(CONFIRM_DELETE, 0, 1) == 0) { cout << CANCELLED; return; }
    // Копия списка для подготовки изменений перед сохранением.
    vector<User> updated = users;
    // Сдвигаем следующие записи влево, затем убираем последний элемент.
    for (int i = index; i < static_cast<int>(updated.size()) - 1; i++)
        updated[i] = updated[i + 1];
    updated.pop_back();
    saveUserChanges(users, updated);
}

bool createAdministrator(User& administrator)
{
    cout << SETUP;
    administrator.role = ADMIN_ROLE;
    if (!readField(LOGIN_PROMPT, administrator.login)
        || !readField(PASSWORD_PROMPT, administrator.password))
    {
        cout << SETUP_ABORTED << '\n';
        return false;
    }
    return true;
}

bool authorize(const vector<User>& users, User& currentUser)
{
    string login;
    string password;
    if (!readField(LOGIN_PROMPT, login) || !readField(PASSWORD_PROMPT, password))
    {
        cout << CANCELLED;
        return false;
    }
    for (int i = 0; i < static_cast<int>(users.size()); i++)
    {
        if (users[i].login == login && users[i].password == password)
        {
            currentUser = users[i];
            cout << LOGIN_SUCCESS;
            return true;
        }
    }
    cout << LOGIN_FAILED;
    return false;
}

void runUserManagement(vector<User>& users, User& currentUser)
{
    while (currentUser.role == ADMIN_ROLE)
    {
        cout << ACCOUNTS_MENU;
        int choice = readNumber(CHOICE_PROMPT, 0, 4);
        switch (choice)
        {
        case 0: return;
        case 1: showUsers(users); break;
        case 2: addUser(users); break;
        case 3: editUser(users, currentUser); break;
        case 4: deleteUser(users, currentUser); break;
        }
    }
}
