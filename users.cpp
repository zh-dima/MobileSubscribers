#include "users.h"
#include "constants.h"
#include "input.h"
#include "storage.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace
{
void showUsers(const std::vector<User>& users)
{
    for (std::size_t index = 0; index < users.size(); ++index)
        std::cout << index + 1 << constants::ACCOUNT_LOGIN << users[index].login
            << constants::ACCOUNT_ROLE << (users[index].role == constants::ADMIN_ROLE
                ? constants::ADMIN_LABEL : constants::USER_LABEL) << '\n';
}

bool readUser(User& user)
{
    if (!readField(constants::LOGIN_PROMPT, user.login)
        || !readField(constants::PASSWORD_PROMPT, user.password)) return false;
    user.role = readNumber(constants::ROLE_PROMPT, 0, 2);
    return user.role != 2;
}

bool isLoginUnique(const std::vector<User>& users, const std::string& login, std::size_t excluded)
{
    for (std::size_t index = 0; index < users.size(); ++index)
        if (index != excluded && users[index].login == login) return false;
    return true;
}

void commitUsers(std::vector<User>& users, std::vector<User>& updated,
    const std::filesystem::path& path)
{
    saveUsers(path, updated);
    users.swap(updated);
    std::cout << constants::SAVED;
}

void addUser(std::vector<User>& users, const std::filesystem::path& path)
{
    User user;
    if (!readUser(user)) { std::cout << constants::CANCELLED; return; }
    if (!isLoginUnique(users, user.login, users.size()))
    { std::cout << constants::DUPLICATE_LOGIN; return; }
    auto updated = users;
    updated.push_back(user);
    commitUsers(users, updated, path);
}

void editUser(std::vector<User>& users, const std::filesystem::path& path, std::string& login)
{
    showUsers(users);
    const int number = readNumber(constants::NUMBER_PROMPT, 0, static_cast<int>(users.size()));
    if (number == 0) return;
    const auto index = static_cast<std::size_t>(number - 1);
    User user;
    if (!readUser(user)) { std::cout << constants::CANCELLED; return; }
    if (!isLoginUnique(users, user.login, index))
    { std::cout << constants::DUPLICATE_LOGIN; return; }
    const auto administrators = std::count_if(users.begin(), users.end(),
        [](const User& account) { return account.role == constants::ADMIN_ROLE; });
    if (administrators == 1 && users[index].role == constants::ADMIN_ROLE
        && user.role != constants::ADMIN_ROLE)
    { std::cout << constants::LAST_ADMIN; return; }
    const bool editingSelf = users[index].login == login;
    auto updated = users;
    updated[index] = user;
    commitUsers(users, updated, path);
    if (editingSelf) login = user.login;
}

void deleteUser(std::vector<User>& users, const std::filesystem::path& path, const std::string& login)
{
    showUsers(users);
    const int number = readNumber(constants::NUMBER_PROMPT, 0, static_cast<int>(users.size()));
    if (number == 0) return;
    if (users[static_cast<std::size_t>(number - 1)].login == login)
    { std::cout << constants::SELF_DELETE; return; }
    if (readNumber(constants::CONFIRM_DELETE, 0, 1) == 0)
    { std::cout << constants::CANCELLED; return; }
    auto updated = users;
    updated.erase(updated.begin() + number - 1);
    commitUsers(users, updated, path);
}
}

const User& findUser(const std::vector<User>& users, const std::string& login)
{
    const auto found = std::find_if(users.begin(), users.end(),
        [&login](const User& user) { return user.login == login; });
    if (found == users.end()) throw std::runtime_error(constants::LOGIN_FAILED);
    return *found;
}

User createAdministrator()
{
    std::cout << constants::SETUP;
    User administrator;
    administrator.role = constants::ADMIN_ROLE;
    if (!readField(constants::LOGIN_PROMPT, administrator.login)
        || !readField(constants::PASSWORD_PROMPT, administrator.password))
        throw std::runtime_error(constants::SETUP_ABORTED);
    return administrator;
}

std::string authenticateUser(const std::vector<User>& users)
{
    std::string login;
    std::string password;
    if (!readField(constants::LOGIN_PROMPT, login)
        || !readField(constants::PASSWORD_PROMPT, password))
    { std::cout << constants::CANCELLED; return {}; }
    const auto found = std::find_if(users.begin(), users.end(),
        [&](const User& user) { return user.login == login && user.password == password; });
    if (found == users.end()) { std::cout << constants::LOGIN_FAILED; return {}; }
    std::cout << constants::LOGIN_SUCCESS;
    return found->login;
}

void runUserManagement(std::vector<User>& users, const std::filesystem::path& path,
    std::string& currentLogin)
{
    while (findUser(users, currentLogin).role == constants::ADMIN_ROLE)
    {
        std::cout << constants::ACCOUNTS_MENU;
        const int choice = readNumber(constants::CHOICE_PROMPT, 0, 4);
        if (choice == 0) return;
        try
        {
            switch (choice)
            {
            case 1: showUsers(users); break;
            case 2: addUser(users, path); break;
            case 3: editUser(users, path, currentLogin); break;
            case 4: deleteUser(users, path, currentLogin); break;
            }
        }
        catch (const std::runtime_error& error)
        { std::cout << constants::ERROR_PREFIX << error.what() << '\n'; }
    }
}
