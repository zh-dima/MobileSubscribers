#pragma once
#include "models.h"
#include <vector>

// Загружает учетные записи из users.txt; true — успех, false — ошибка.
bool loadUsers(std::vector<User>& users);
// Загружает абонентов из subscribers.txt; true — успех, false — ошибка.
bool loadSubscribers(std::vector<Subscriber>& subscribers);
// Записывает учетные записи в файл; возвращает признак успеха.
bool saveUsers(const std::vector<User>& users);
// Записывает абонентов в файл; возвращает признак успеха.
bool saveSubscribers(const std::vector<Subscriber>& subscribers);
// Загружает данные; при отсутствии файлов создает администратора и пустой список абонентов.
bool initializeData(std::vector<User>& users, std::vector<Subscriber>& subscribers);
