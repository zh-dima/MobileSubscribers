#pragma once
#include "models.h"
#include <vector>

// Предоставляет администратору доступ к абонентам и учетным записям.
void adminMenu(std::vector<Subscriber>& subscribers, std::vector<User>& users, User& currentUser);
// Открывает работу с абонентами без права изменять записи.
void userMenu(std::vector<Subscriber>& subscribers);
