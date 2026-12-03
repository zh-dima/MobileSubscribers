#pragma once
#include "models.h"
#include <filesystem>
#include <vector>

// Консольные операции с локальным вектором абонентов.
void showSubscribers(const std::vector<Subscriber>& subscribers);
void runSubscriberMenu(std::vector<Subscriber>& subscribers,
    const std::filesystem::path& path, bool administrator);
