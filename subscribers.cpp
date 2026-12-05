#include "subscribers.h"
#include "constants.h"
#include "input.h"
#include "storage.h"
#include <iostream>

using namespace std;

void showSubscriber(const Subscriber& subscriber, int number)
{
    cout << SEPARATOR << number << ". "
         << SUBSCRIBER_LABELS[0] << subscriber.surname << ' '
         << subscriber.name << ' ' << subscriber.patronymic << '\n'
         << SUBSCRIBER_LABELS[1] << subscriber.phone << '\n'
         << SUBSCRIBER_LABELS[2] << subscriber.connectionYear << '\n'
         << SUBSCRIBER_LABELS[3] << subscriber.tariff << '\n';
}

void showSubscribers(const vector<Subscriber>& subscribers)
{
    if (subscribers.empty()) cout << EMPTY;
    for (int i = 0; i < static_cast<int>(subscribers.size()); i++)
        showSubscriber(subscribers[i], i + 1);
    cout << RECORD_COUNT << subscribers.size() << '\n';
}

bool readSubscriber(Subscriber& subscriber)
{
    if (!readField(SURNAME_PROMPT, subscriber.surname)) return false;
    if (!readField(NAME_PROMPT, subscriber.name)) return false;
    if (!readField(PATRONYMIC_PROMPT, subscriber.patronymic)) return false;
    while (true)
    {
        if (!readField(PHONE_PROMPT, subscriber.phone)) return false;
        if (isValidPhone(subscriber.phone)) break;
        cout << INVALID_PHONE;
    }
    if (!readYear(YEAR_PROMPT, subscriber.connectionYear)) return false;
    return readField(TARIFF_PROMPT, subscriber.tariff);
}

bool isPhoneUnique(const vector<Subscriber>& subscribers, const string& phone, int excludedIndex)
{
    for (int i = 0; i < static_cast<int>(subscribers.size()); i++)
        if (i != excludedIndex && subscribers[i].phone == phone) return false;
    return true;
}

// При ошибке записи исходный вектор остается без изменений.
void saveSubscriberChanges(vector<Subscriber>& subscribers, const vector<Subscriber>& updated)
{
    if (saveSubscribers(updated))
    {
        subscribers = updated;
        cout << SAVED;
    }
    else cout << SAVE_ERROR << SUBSCRIBERS_FILE << '\n';
}

void addSubscriber(vector<Subscriber>& subscribers)
{
    if (subscribers.size() >= MAX_RECORDS) { cout << RECORD_LIMIT; return; }
    Subscriber subscriber;
    if (!readSubscriber(subscriber)) { cout << CANCELLED; return; }
    if (!isPhoneUnique(subscribers, subscriber.phone, -1)) { cout << DUPLICATE_PHONE; return; }
    // Копия списка для подготовки изменений перед сохранением.
    vector<Subscriber> updated = subscribers;
    updated.push_back(subscriber);
    saveSubscriberChanges(subscribers, updated);
}

int selectSubscriber(const vector<Subscriber>& subscribers)
{
    showSubscribers(subscribers);
    if (subscribers.empty()) return 0;
    return readNumber(NUMBER_PROMPT, 0, static_cast<int>(subscribers.size()));
}

void editSubscriber(vector<Subscriber>& subscribers)
{
    int number = selectSubscriber(subscribers);
    if (number == 0) return;
    // Перевод номера записи в индекс вектора.
    int index = number - 1;
    Subscriber subscriber;
    if (!readSubscriber(subscriber)) { cout << CANCELLED; return; }
    if (!isPhoneUnique(subscribers, subscriber.phone, index)) { cout << DUPLICATE_PHONE; return; }
    // Копия списка для подготовки изменений перед сохранением.
    vector<Subscriber> updated = subscribers;
    updated[index] = subscriber;
    saveSubscriberChanges(subscribers, updated);
}

void deleteSubscriber(vector<Subscriber>& subscribers)
{
    int number = selectSubscriber(subscribers);
    if (number == 0) return;
    if (readNumber(CONFIRM_DELETE, 0, 1) == 0) { cout << CANCELLED; return; }
    // Копия списка для подготовки изменений перед сохранением.
    vector<Subscriber> updated = subscribers;
    // Сдвиг влево заполняет место удаляемого элемента.
    for (int i = number - 1; i < static_cast<int>(updated.size()) - 1; i++)
        updated[i] = updated[i + 1];
    updated.pop_back();
    saveSubscriberChanges(subscribers, updated);
}

void searchSubscribers(const vector<Subscriber>& subscribers)
{
    cout << SEARCH_FIELD_MENU;
    int field = readNumber(CHOICE_PROMPT, 0, 3);
    if (field == 0) return;
    string query;
    if (!readField(QUERY_PROMPT, query)) return;
    // Записи, удовлетворяющие условию поиска.
    vector<Subscriber> found;
    for (int i = 0; i < static_cast<int>(subscribers.size()); i++)
    {
        string value;
        if (field == 1) value = subscribers[i].surname;
        if (field == 2) value = subscribers[i].phone;
        if (field == 3) value = subscribers[i].tariff;
        // npos означает, что искомая подстрока не найдена.
        if (value.find(query) != string::npos) found.push_back(subscribers[i]);
    }
    if (found.empty()) cout << NOT_FOUND;
    showSubscribers(found);
}

bool isSubscriberLess(const Subscriber& left, const Subscriber& right, int field)
{
    if (field == 1) return left.surname < right.surname;
    if (field == 2) return left.phone < right.phone;
    return left.connectionYear < right.connectionYear;
}

bool isWrongOrder(const Subscriber& left, const Subscriber& right, int field, int direction)
{
    if (direction == 1) return isSubscriberLess(right, left, field);
    return isSubscriberLess(left, right, field);
}

void sortSubscribers(vector<Subscriber>& subscribers)
{
    cout << SORT_FIELD_MENU;
    int field = readNumber(CHOICE_PROMPT, 0, 3);
    if (field == 0) return;
    int direction = readNumber(SORT_DIRECTION, 0, 2);
    if (direction == 0) return;
    int count = static_cast<int>(subscribers.size());
    // Пузырьковая сортировка: сравниваем соседей; после прохода последний элемент уже отсортирован.
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (isWrongOrder(subscribers[j], subscribers[j + 1], field, direction))
            {
                Subscriber temporary = subscribers[j];
                subscribers[j] = subscribers[j + 1];
                subscribers[j + 1] = temporary;
            }
        }
    }
    cout << SORTED;
    showSubscribers(subscribers);
}

void countSubscribersByYear(const vector<Subscriber>& subscribers)
{
    int year = 0;
    if (!readYear(YEAR_PROMPT, year)) return;
    int count = 0;
    for (int i = 0; i < static_cast<int>(subscribers.size()); i++)
    {
        // Учитываем заданный год и все последующие годы.
        if (subscribers[i].connectionYear >= year)
        {
            count++;
            showSubscriber(subscribers[i], count);
        }
    }
    if (count == 0) cout << NOT_FOUND;
    cout << TOTAL << count << '\n';
}

void runSubscriberMenu(vector<Subscriber>& subscribers, bool administrator)
{
    while (true)
    {
        cout << SUBSCRIBER_TITLE;
        if (administrator) cout << EDIT_MENU;
        cout << PROCESS_MENU;
        int choice = readNumber(CHOICE_PROMPT, 0, 7);
        if (!administrator && choice >= 2 && choice <= 4)
        {
            cout << ACCESS_DENIED;
            continue;
        }
        switch (choice)
        {
        case 0: return;
        case 1: showSubscribers(subscribers); break;
        case 2: addSubscriber(subscribers); break;
        case 3: editSubscriber(subscribers); break;
        case 4: deleteSubscriber(subscribers); break;
        case 5: searchSubscribers(subscribers); break;
        case 6: sortSubscribers(subscribers); break;
        case 7: countSubscribersByYear(subscribers); break;
        }
    }
}
