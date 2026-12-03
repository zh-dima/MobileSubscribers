#pragma once
#include "models.h"
#include <cstdint>
#include <filesystem>
#include <vector>

// Загрузка выполняется один раз. Сохранение заменяет файл после полной записи.
std::vector<User> loadUsers(const std::filesystem::path& path);
std::vector<Subscriber> loadSubscribers(const std::filesystem::path& path);
void saveUsers(const std::filesystem::path& path, const std::vector<User>& users);
void saveSubscribers(const std::filesystem::path& path, const std::vector<Subscriber>& subscribers);
// Блокировка каталога предотвращает одновременную запись двумя экземплярами.
struct DataLock { std::intptr_t handle = -1; };
DataLock lockDataDirectory(const std::filesystem::path& directory);
void unlockDataDirectory(DataLock lock);
