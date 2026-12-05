#pragma once
#include "models.h"
#include <vector>

bool loadUsers(std::vector<User>& users);
bool loadSubscribers(std::vector<Subscriber>& subscribers);
bool saveUsers(const std::vector<User>& users);
bool saveSubscribers(const std::vector<Subscriber>& subscribers);
bool initializeData(std::vector<User>& users, std::vector<Subscriber>& subscribers);
