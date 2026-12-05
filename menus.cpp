#include "menus.h"
#include "constants.h"
#include "input.h"
#include "subscribers.h"
#include "users.h"
#include <iostream>

using namespace std;

void userMenu(vector<Subscriber>& subscribers)
{
    while (true)
    {
        cout << USER_MENU;
        int choice = readNumber(CHOICE_PROMPT, 0, 1);
        if (choice == 0) return;
        runSubscriberMenu(subscribers, false);
    }
}

void adminMenu(vector<Subscriber>& subscribers, vector<User>& users, User& currentUser)
{
    while (currentUser.role == ADMIN_ROLE)
    {
        cout << ADMIN_MENU;
        int choice = readNumber(CHOICE_PROMPT, 0, 2);
        if (choice == 0) return;
        if (choice == 1) runSubscriberMenu(subscribers, true);
        if (choice == 2) runUserManagement(users, currentUser);
    }
    // После понижения собственной роли доступны только функции пользователя.
    userMenu(subscribers);
}
