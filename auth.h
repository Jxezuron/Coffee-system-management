#ifndef AUTH_H
#define AUTH_H

#include <string>
using namespace std;

const int MAX_USERS = 50;

struct User {
    int id;
    string username;
    string password;
    string role;
};

void setupUsers(User users[], int &userCount);
int findUser(User users[], int userCount, string username);
int login(User users[], int userCount);
int switchAccount(User users[], int userCount, int currentIndex);
void sortUsersByName(User users[], int userCount);
void showUsers(User users[], int userCount);
void addUser(User users[], int &userCount);
void userMenu(User users[], int &userCount, User currentUser);

#endif
