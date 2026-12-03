#include "constants.h"
#include "input.h"
#include "storage.h"
#include "subscribers.h"
#include "users.h"
#include <filesystem>
#include <iostream>
#include <stdexcept>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

namespace
{
void runSession(std::vector<User>& users, std::vector<Subscriber>& subscribers,
    const std::filesystem::path& directory, std::string login)
{
    while (true)
    {
        const bool administrator = findUser(users, login).role == constants::ADMIN_ROLE;
        std::cout << (administrator ? constants::ADMIN_MENU : constants::USER_MENU);
        const int choice = readNumber(constants::CHOICE_PROMPT, 0, administrator ? 2 : 1);
        if (choice == 0) return;
        if (choice == 1) runSubscriberMenu(subscribers, directory / constants::SUBSCRIBERS_FILE, administrator);
        if (choice == 2 && administrator) runUserManagement(users, directory / constants::USERS_FILE, login);
    }
}

void runApplication(const std::filesystem::path& directory)
{
    // Векторы загружаются один раз и передаются в функции по ссылке.
    std::vector<User> users;
    const auto usersPath = directory / constants::USERS_FILE;
    if (std::filesystem::exists(usersPath)) users = loadUsers(usersPath);
    else
    {
        users.push_back(createAdministrator());
        saveUsers(usersPath, users);
        std::cout << constants::ADMIN_CREATED;
    }
    std::vector<Subscriber> subscribers;
    const auto subscribersPath = directory / constants::SUBSCRIBERS_FILE;
    if (std::filesystem::exists(subscribersPath)) subscribers = loadSubscribers(subscribersPath);
    else
    {
        saveSubscribers(subscribersPath, subscribers);
        std::cout << constants::SUBSCRIBERS_CREATED;
    }
    while (true)
    {
        std::cout << constants::AUTH_MENU;
        if (readNumber(constants::CHOICE_PROMPT, 0, 1) == 0) return;
        const auto login = authenticateUser(users);
        if (!login.empty()) runSession(users, subscribers, directory, login);
    }
}
}

#ifdef _WIN32
int wmain(int argc, wchar_t* argv[])
#else
int main(int argc, char* argv[])
#endif
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    DataLock lock;
    int exitCode = 0;
    try
    {
        if (argc != 1 && (argc != 3 || std::filesystem::path(argv[1]).u8string() != constants::DIRECTORY_OPTION))
            throw std::runtime_error(constants::USAGE);
        const auto directory = argc == 3 ? std::filesystem::path(argv[2])
            : std::filesystem::path(constants::DEFAULT_DIRECTORY);
        std::filesystem::create_directories(directory);
        lock = lockDataDirectory(directory);
        runApplication(directory);
        std::cout << constants::GOODBYE;
    }
    catch (const InputClosed&) { std::cout << '\n' << constants::INPUT_CLOSED; }
    catch (const std::exception& error)
    {
        std::cerr << constants::ERROR_PREFIX << error.what() << '\n';
        exitCode = 1;
    }
    unlockDataDirectory(lock);
    return exitCode;
}
