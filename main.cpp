#include "constants.h"
#include "input.h"
#include "menus.h"
#include "storage.h"
#include "users.h"
#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    vector<User> users;
    vector<Subscriber> subscribers;
    if (!initializeData(users, subscribers)) return 1;

    while (true)
    {
        cout << AUTH_MENU;
        int choice = readNumber(CHOICE_PROMPT, 0, 1);
        if (choice == 0) break;

        User currentUser;
        if (authorize(users, currentUser))
        {
            if (currentUser.role == ADMIN_ROLE)
                adminMenu(subscribers, users, currentUser);
            else
                userMenu(subscribers);
        }
    }

    bool usersSaved = saveUsers(users);
    bool subscribersSaved = saveSubscribers(subscribers);
    if (!usersSaved) cout << SAVE_ERROR << USERS_FILE << '\n';
    if (!subscribersSaved) cout << SAVE_ERROR << SUBSCRIBERS_FILE << '\n';
    if (!usersSaved || !subscribersSaved) return 1;
    cout << GOODBYE;
    return 0;
}
