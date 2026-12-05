#pragma once
#include "models.h"
#include <vector>

void adminMenu(std::vector<Subscriber>& subscribers, std::vector<User>& users, User& currentUser);
void userMenu(std::vector<Subscriber>& subscribers);
