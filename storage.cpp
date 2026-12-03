#include "storage.h"
#include "constants.h"
#include "input.h"
#include <fstream>
#include <iomanip>
#include <set>
#include <sstream>
#include <stdexcept>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

namespace
{
std::ifstream openData(const std::filesystem::path& path, const char* header)
{
    std::ifstream input(path);
    if (!input) throw std::runtime_error(constants::FILE_ERROR + path.u8string());
    std::string line;
    if (!std::getline(input, line)) throw std::runtime_error(constants::FORMAT_ERROR + path.u8string());
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != header) throw std::runtime_error(constants::FORMAT_ERROR + path.u8string());
    return input;
}

void checkLine(std::istringstream& record, bool valid, const std::filesystem::path& path)
{
    record >> std::ws;
    if (!valid || !record.eof()) throw std::runtime_error(constants::FORMAT_ERROR + path.u8string());
}

void checkRead(const std::ifstream& input, const std::filesystem::path& path)
{
    if (input.bad()) throw std::runtime_error(constants::FILE_ERROR + path.u8string());
}

// Временный файл создается рядом с основным, чтобы замена была в одной файловой системе.
void replaceData(const std::filesystem::path& path, const std::string& data)
{
    auto temporary = path;
    temporary += constants::TEMP_SUFFIX;
    std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
    output << data;
    output.flush();
    const bool written = static_cast<bool>(output);
    output.close();
    bool replaced = false;
    if (written && output)
    {
#ifdef _WIN32
        replaced = MoveFileExW(temporary.c_str(), path.c_str(),
            MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
        std::error_code error;
        std::filesystem::rename(temporary, path, error);
        replaced = !error;
#endif
    }
    if (!replaced)
    {
        std::error_code ignored;
        std::filesystem::remove(temporary, ignored);
        throw std::runtime_error(constants::SAVE_ERROR + path.u8string());
    }
}
}

std::vector<User> loadUsers(const std::filesystem::path& path)
{
    auto input = openData(path, constants::USERS_HEADER);
    std::vector<User> users;
    std::set<std::string> logins;
    std::string line;
    bool hasAdministrator = false;
    while (std::getline(input, line))
    {
        std::istringstream record(line);
        User user;
        const bool parsed = static_cast<bool>(record >> std::quoted(user.login)
            >> std::quoted(user.password) >> user.role);
        const bool valid = parsed && isValidField(user.login) && user.login != constants::CANCEL
            && isValidField(user.password) && user.password != constants::CANCEL
            && (user.role == constants::ADMIN_ROLE || user.role == constants::USER_ROLE)
            && logins.insert(user.login).second;
        checkLine(record, valid, path);
        hasAdministrator = hasAdministrator || user.role == constants::ADMIN_ROLE;
        users.push_back(user);
    }
    checkRead(input, path);
    if (!hasAdministrator) throw std::runtime_error(constants::FORMAT_ERROR + path.u8string());
    return users;
}

std::vector<Subscriber> loadSubscribers(const std::filesystem::path& path)
{
    auto input = openData(path, constants::SUBSCRIBERS_HEADER);
    std::vector<Subscriber> subscribers;
    std::set<std::string> phones;
    std::string line;
    while (std::getline(input, line))
    {
        std::istringstream record(line);
        Subscriber subscriber;
        const bool parsed = static_cast<bool>(record >> std::quoted(subscriber.fullName)
            >> std::quoted(subscriber.phone) >> subscriber.connectionYear >> std::quoted(subscriber.tariff));
        const bool valid = parsed && isValidField(subscriber.fullName) && isValidPhone(subscriber.phone)
            && isValidYear(subscriber.connectionYear) && isValidField(subscriber.tariff)
            && phones.insert(subscriber.phone).second;
        checkLine(record, valid, path);
        subscribers.push_back(subscriber);
    }
    checkRead(input, path);
    return subscribers;
}

void saveUsers(const std::filesystem::path& path, const std::vector<User>& users)
{
    std::ostringstream data;
    data << constants::USERS_HEADER << '\n';
    for (const auto& user : users)
        data << std::quoted(user.login) << ' ' << std::quoted(user.password) << ' ' << user.role << '\n';
    replaceData(path, data.str());
}

void saveSubscribers(const std::filesystem::path& path, const std::vector<Subscriber>& subscribers)
{
    std::ostringstream data;
    data << constants::SUBSCRIBERS_HEADER << '\n';
    for (const auto& subscriber : subscribers)
        data << std::quoted(subscriber.fullName) << ' ' << std::quoted(subscriber.phone) << ' '
             << subscriber.connectionYear << ' ' << std::quoted(subscriber.tariff) << '\n';
    replaceData(path, data.str());
}

DataLock lockDataDirectory(const std::filesystem::path& directory)
{
    const auto path = directory / constants::LOCK_FILE;
#ifdef _WIN32
    const auto handle = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
        nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (handle == INVALID_HANDLE_VALUE) throw std::runtime_error(constants::LOCK_ERROR);
    return {reinterpret_cast<std::intptr_t>(handle)};
#else
    const int handle = open(path.c_str(), O_CREAT | O_RDWR, 0600);
    if (handle < 0) throw std::runtime_error(constants::LOCK_ERROR);
    if (flock(handle, LOCK_EX | LOCK_NB) != 0)
    {
        close(handle);
        throw std::runtime_error(constants::LOCK_ERROR);
    }
    return {handle};
#endif
}

void unlockDataDirectory(DataLock lock)
{
    if (lock.handle == -1) return;
#ifdef _WIN32
    CloseHandle(reinterpret_cast<HANDLE>(lock.handle));
#else
    close(static_cast<int>(lock.handle));
#endif
}
