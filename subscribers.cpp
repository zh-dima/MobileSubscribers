#include "subscribers.h"
#include "constants.h"
#include "input.h"
#include "storage.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

void showSubscribers(const std::vector<Subscriber>& subscribers)
{
    if (subscribers.empty()) std::cout << constants::EMPTY;
    for (std::size_t index = 0; index < subscribers.size(); ++index)
    {
        const auto& subscriber = subscribers[index];
        std::cout << constants::SEPARATOR << index + 1 << ". "
            << constants::SUBSCRIBER_LABELS[0] << subscriber.fullName << '\n'
            << constants::SUBSCRIBER_LABELS[1] << subscriber.phone << '\n'
            << constants::SUBSCRIBER_LABELS[2] << subscriber.connectionYear << '\n'
            << constants::SUBSCRIBER_LABELS[3] << subscriber.tariff << '\n';
    }
    std::cout << constants::RECORD_COUNT << subscribers.size() << '\n';
}

namespace
{
bool readSubscriber(Subscriber& subscriber)
{
    if (!readField(constants::FULL_NAME_PROMPT, subscriber.fullName)) return false;
    while (true)
    {
        if (!readField(constants::PHONE_PROMPT, subscriber.phone)) return false;
        if (isValidPhone(subscriber.phone)) break;
        std::cout << constants::INVALID_PHONE;
    }
    return readYear(constants::YEAR_PROMPT, subscriber.connectionYear)
        && readField(constants::TARIFF_PROMPT, subscriber.tariff);
}

bool isPhoneUnique(const std::vector<Subscriber>& subscribers, const std::string& phone,
    std::size_t excluded)
{
    for (std::size_t index = 0; index < subscribers.size(); ++index)
        if (index != excluded && subscribers[index].phone == phone) return false;
    return true;
}

void commitSubscribers(std::vector<Subscriber>& subscribers, std::vector<Subscriber>& updated,
    const std::filesystem::path& path)
{
    // Память меняется только после успешной записи файла.
    saveSubscribers(path, updated);
    subscribers.swap(updated);
    std::cout << constants::SAVED;
}

void addSubscriber(std::vector<Subscriber>& subscribers, const std::filesystem::path& path)
{
    Subscriber subscriber;
    if (!readSubscriber(subscriber)) { std::cout << constants::CANCELLED; return; }
    if (!isPhoneUnique(subscribers, subscriber.phone, subscribers.size()))
    { std::cout << constants::DUPLICATE_PHONE; return; }
    auto updated = subscribers;
    updated.push_back(subscriber);
    commitSubscribers(subscribers, updated, path);
}

int selectSubscriber(const std::vector<Subscriber>& subscribers)
{
    showSubscribers(subscribers);
    if (subscribers.empty()) return 0;
    return readNumber(constants::NUMBER_PROMPT, 0, static_cast<int>(subscribers.size()));
}

void editSubscriber(std::vector<Subscriber>& subscribers, const std::filesystem::path& path)
{
    const int number = selectSubscriber(subscribers);
    if (number == 0) return;
    Subscriber subscriber;
    if (!readSubscriber(subscriber)) { std::cout << constants::CANCELLED; return; }
    const auto index = static_cast<std::size_t>(number - 1);
    if (!isPhoneUnique(subscribers, subscriber.phone, index))
    { std::cout << constants::DUPLICATE_PHONE; return; }
    auto updated = subscribers;
    updated[index] = subscriber;
    commitSubscribers(subscribers, updated, path);
}

void deleteSubscriber(std::vector<Subscriber>& subscribers, const std::filesystem::path& path)
{
    const int number = selectSubscriber(subscribers);
    if (number == 0) return;
    if (readNumber(constants::CONFIRM_DELETE, 0, 1) == 0)
    { std::cout << constants::CANCELLED; return; }
    auto updated = subscribers;
    updated.erase(updated.begin() + number - 1);
    commitSubscribers(subscribers, updated, path);
}

void searchSubscribers(const std::vector<Subscriber>& subscribers)
{
    std::cout << constants::FIELD_MENU;
    const int field = readNumber(constants::CHOICE_PROMPT, 0, 4);
    if (field == 0) return;
    int year = 0;
    std::string query;
    if (field == 3 && !readYear(constants::YEAR_PROMPT, year)) return;
    if (field != 3 && !readField(constants::QUERY_PROMPT, query)) return;
    std::vector<Subscriber> found;
    for (const auto& subscriber : subscribers)
    {
        bool matches = false;
        switch (field)
        {
        case 1: matches = subscriber.fullName.find(query) != std::string::npos; break;
        case 2: matches = subscriber.phone.find(query) != std::string::npos; break;
        case 3: matches = subscriber.connectionYear == year; break;
        case 4: matches = subscriber.tariff.find(query) != std::string::npos; break;
        }
        if (matches) found.push_back(subscriber);
    }
    if (found.empty()) std::cout << constants::NOT_FOUND;
    showSubscribers(found);
}

bool isSubscriberLess(const Subscriber& left, const Subscriber& right, int field)
{
    switch (field)
    {
    case 1: return left.fullName < right.fullName;
    case 2: return left.phone < right.phone;
    case 3: return left.connectionYear < right.connectionYear;
    case 4: return left.tariff < right.tariff;
    default: return false;
    }
}

void sortSubscribers(std::vector<Subscriber>& subscribers)
{
    std::cout << constants::FIELD_MENU;
    const int field = readNumber(constants::CHOICE_PROMPT, 0, 4);
    if (field == 0) return;
    const int direction = readNumber(constants::SORT_DIRECTION, 0, 2);
    if (direction == 0) return;
    std::stable_sort(subscribers.begin(), subscribers.end(),
        [field, direction](const Subscriber& left, const Subscriber& right)
        { return direction == 1 ? isSubscriberLess(left, right, field)
                                : isSubscriberLess(right, left, field); });
    std::cout << constants::SORTED;
    showSubscribers(subscribers);
}

void showSubscribersSinceYear(const std::vector<Subscriber>& subscribers)
{
    int year = 0;
    if (!readYear(constants::YEAR_PROMPT, year)) return;
    std::vector<Subscriber> found;
    for (const auto& subscriber : subscribers)
        if (subscriber.connectionYear >= year) found.push_back(subscriber);
    showSubscribers(found);
    std::cout << constants::TOTAL << found.size() << '\n';
}

void executeSubscriberChoice(int choice, std::vector<Subscriber>& subscribers,
    const std::filesystem::path& path)
{
    switch (choice)
    {
    case 1: showSubscribers(subscribers); break;
    case 2: addSubscriber(subscribers, path); break;
    case 3: editSubscriber(subscribers, path); break;
    case 4: deleteSubscriber(subscribers, path); break;
    case 5: searchSubscribers(subscribers); break;
    case 6: sortSubscribers(subscribers); break;
    case 7: showSubscribersSinceYear(subscribers); break;
    }
}
}

void runSubscriberMenu(std::vector<Subscriber>& subscribers,
    const std::filesystem::path& path, bool administrator)
{
    while (true)
    {
        std::cout << constants::SUBSCRIBER_TITLE;
        if (administrator) std::cout << constants::EDIT_MENU;
        std::cout << constants::PROCESS_MENU;
        const int choice = readNumber(constants::CHOICE_PROMPT, 0, 7);
        if (choice == 0) return;
        if (!administrator && choice >= 2 && choice <= 4)
        { std::cout << constants::ACCESS_DENIED; continue; }
        try { executeSubscriberChoice(choice, subscribers, path); }
        catch (const std::runtime_error& error)
        { std::cout << constants::ERROR_PREFIX << error.what() << '\n'; }
    }
}
