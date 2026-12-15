#include "auth.h"
#include "utils.h"
#include <iostream>
#include <iomanip>

using namespace std;

void setupUsers(User users[], int &userCount) {
    userCount = 0;
    users[userCount++] = {1, "admin", "1234", "Admin"};
    users[userCount++] = {2, "lihuy", "1111", "Staff"};
    users[userCount++] = {3, "ley", "1111", "Staff"};
}

int findUser(User users[], int userCount, string username) {
    string target = toLower(username);
    for (int i = 0; i < userCount; i++) {
        if (toLower(users[i].username) == target) {
            return i;
        }
    }
    return -1;
}

int login(User users[], int userCount) {
    while (true) {
        cout << "\n--------------------------------------\n";
        cout << "      COFFEE SHOP SYSTEM - LOGIN      \n";
        cout << "--------------------------------------\n";
        cout << "Demo accounts: admin / 1234, Lihuy / 1111\n";
        cout << "1. Login\n";
        cout << "0. Exit\n";

        int choice = getInt("Choice: ");
        if (choice == 0) {
            return -1;
        }
        if (choice != 1) {
            cout << "Invalid choice.\n";
            continue;
        }

        string name = getText("Username: ");
        string pass = getText("Password: ");

        int index = findUser(users, userCount, name);
        if (index != -1 && users[index].password == pass) {
            cout << "\nLogin success! Welcome " << users[index].username
                 << " (" << users[index].role << ").\n";
            return index;
        }

        cout << "Wrong username or password.\n";
    }
}

int switchAccount(User users[], int userCount, int currentIndex) {
    cout << "\n--- Switch Account ---\n";
    string name = getText("Username: ");
    string pass = getText("Password: ");

    int index = findUser(users, userCount, name);
    if (index != -1 && users[index].password == pass) {
        cout << "Switched account to " << users[index].username
             << " (" << users[index].role << ").\n";
        return index;
    }

    cout << "Wrong username or password. Staying as "
         << users[currentIndex].username << ".\n";
    return currentIndex;
}

// Bubble Sort users A-Z before showing them
void sortUsersByName(User users[], int userCount) {
    for (int i = 0; i < userCount - 1; i++) {
        for (int j = 0; j < userCount - i - 1; j++) {
            if (toLower(users[j].username) > toLower(users[j + 1].username)) {
                User temp = users[j];
                users[j] = users[j + 1];
                users[j + 1] = temp;
            }
        }
    }
}

void showUsers(User users[], int userCount) {
    // Automatically sort users using Bubble Sort inside display function
    sortUsersByName(users, userCount);

    cout << "\n--- Staff & Admin Accounts (Sorted A-Z) ---\n";
    cout << left << setw(6) << "ID"
         << setw(18) << "Username"
         << setw(10) << "Role" << "\n";
    cout << "--------------------------------------\n";
    for (int i = 0; i < userCount; i++) {
        cout << left << setw(6) << users[i].id
             << setw(18) << users[i].username
             << setw(10) << users[i].role << "\n";
    }
}

void addUser(User users[], int &userCount) {
    if (userCount >= MAX_USERS) {
        cout << "User list is full.\n";
        return;
    }

    string name = getText("New username: ");
    if (findUser(users, userCount, name) != -1) {
        cout << "That username is already taken.\n";
        return;
    }

    string pass = getText("New password: ");
    int roleChoice = getInt("Role (1 = Admin, 2 = Staff): ");
    string role = "Staff";
    if (roleChoice == 1) {
        role = "Admin";
    }

    int newId = userCount + 1;
    users[userCount++] = {newId, name, pass, role};
    cout << "Account created for " << name << ".\n";
}

void userMenu(User users[], int &userCount, User currentUser) {
    while (true) {
        cout << "\n--- User Accounts ---\n";
        cout << "1. View All Users\n";
        cout << "2. Add New User (Admin only)\n";
        cout << "0. Back\n";

        int choice = getInt("Choice: ");
        if (choice == 0) break;

        if (choice == 1) {
            showUsers(users, userCount);
        } else if (choice == 2) {
            if (currentUser.role != "Admin") {
                cout << "Only Admin can add new users.\n";
            } else {
                addUser(users, userCount);
            }
        } else {
            cout << "Invalid choice.\n";
        }
    }
}
