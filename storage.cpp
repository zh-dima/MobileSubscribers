#include "storage.h"
#include "constants.h"
#include "input.h"
#include "users.h"
#include <fstream>
#include <iostream>

using namespace std;

// Каждое поле хранится на отдельной строке; удаляем возможный символ CR в конце.
bool readFileLine(ifstream& file, string& value)
{
    if (!getline(file, value)) return false;
    if (!value.empty() && value.back() == '\r') value.pop_back();
    return true;
}

bool readFileNumber(ifstream& file, int& value)
{
    string text;
    if (!readFileLine(file, text)) return false;
    return isInteger(text, value);
}

// После заявленного количества записей допускаются только пустые строки.
bool isFileEnd(ifstream& file)
{
    string text;
    while (getline(file, text))
        if (!trimSpaces(text).empty()) return false;
    return !file.bad();
}

bool loadUsers(vector<User>& users)
{
    ifstream file(USERS_FILE);
    int count = 0;
    // Первая строка — количество записей; нужна хотя бы одна учетная запись.
    if (!readFileNumber(file, count) || count < 1 || count > MAX_RECORDS) return false;
    users.clear();
    int administrators = 0;
    for (int i = 0; i < count; i++)
    {
        User user;
        if (!readFileLine(file, user.login) || !readFileLine(file, user.password)
            || !readFileNumber(file, user.role)) return false;
        if (!isValidField(user.login) || user.login == CANCEL
            || !isValidField(user.password) || user.password == CANCEL) return false;
        if (user.role != ADMIN_ROLE && user.role != USER_ROLE) return false;
        if (!isLoginUnique(users, user.login, -1)) return false;
        if (user.role == ADMIN_ROLE) administrators++;
        users.push_back(user);
    }
    return administrators > 0 && isFileEnd(file);
}

bool loadSubscribers(vector<Subscriber>& subscribers)
{
    ifstream file(SUBSCRIBERS_FILE);
    int count = 0;
    if (!readFileNumber(file, count) || count < 0 || count > MAX_RECORDS) return false;
    subscribers.clear();
    for (int i = 0; i < count; i++)
    {
        Subscriber subscriber;
        if (!readFileLine(file, subscriber.surname) || !readFileLine(file, subscriber.name)
            || !readFileLine(file, subscriber.patronymic) || !readFileLine(file, subscriber.phone)
            || !readFileNumber(file, subscriber.connectionYear)
            || !readFileLine(file, subscriber.tariff)) return false;
        if (!isValidField(subscriber.surname) || !isValidField(subscriber.name)
            || !isValidField(subscriber.patronymic) || !isValidPhone(subscriber.phone)
            || !isValidYear(subscriber.connectionYear) || !isValidField(subscriber.tariff)) return false;
        for (int j = 0; j < static_cast<int>(subscribers.size()); j++)
            if (subscribers[j].phone == subscriber.phone) return false;
        subscribers.push_back(subscriber);
    }
    return isFileEnd(file);
}

bool saveUsers(const vector<User>& users)
{
    ofstream file(USERS_FILE);
    if (!file.is_open()) return false;
    // Сначала количество записей, затем логин, пароль и роль каждой записи.
    file << users.size() << '\n';
    for (int i = 0; i < static_cast<int>(users.size()); i++)
    {
        file << users[i].login << '\n';
        file << users[i].password << '\n';
        file << users[i].role << '\n';
    }
    file.close();
    return !file.fail();
}

bool saveSubscribers(const vector<Subscriber>& subscribers)
{
    ofstream file(SUBSCRIBERS_FILE);
    if (!file.is_open()) return false;
    // После количества записей идут шесть полей каждого абонента.
    file << subscribers.size() << '\n';
    for (int i = 0; i < static_cast<int>(subscribers.size()); i++)
    {
        file << subscribers[i].surname << '\n';
        file << subscribers[i].name << '\n';
        file << subscribers[i].patronymic << '\n';
        file << subscribers[i].phone << '\n';
        file << subscribers[i].connectionYear << '\n';
        file << subscribers[i].tariff << '\n';
    }
    file.close();
    return !file.fail();
}

bool initializeData(vector<User>& users, vector<Subscriber>& subscribers)
{
    ifstream usersFile(USERS_FILE);
    if (usersFile.is_open())
    {
        usersFile.close();
        if (!loadUsers(users)) { cout << FORMAT_ERROR << USERS_FILE << '\n'; return false; }
    }
    else
    {
        User administrator;
        if (!createAdministrator(administrator)) return false;
        users.push_back(administrator);
        if (!saveUsers(users)) { cout << SAVE_ERROR << USERS_FILE << '\n'; return false; }
        cout << ADMIN_CREATED;
    }
    ifstream subscribersFile(SUBSCRIBERS_FILE);
    if (subscribersFile.is_open())
    {
        subscribersFile.close();
        if (!loadSubscribers(subscribers)) { cout << FORMAT_ERROR << SUBSCRIBERS_FILE << '\n'; return false; }
    }
    else
    {
        if (!saveSubscribers(subscribers)) { cout << SAVE_ERROR << SUBSCRIBERS_FILE << '\n'; return false; }
        cout << SUBSCRIBERS_CREATED;
    }
    return true;
}
