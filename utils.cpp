#include "utils.h"
#include <iostream>

using namespace std;

int getInt(string prompt) {
    int num;
    while (true) {
        cout << prompt;
        if (cin >> num) {
            cin.ignore(1000, '\n');
            return num;
        }
        cout << "Invalid number, please try again.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

double getDouble(string prompt) {
    double num;
    while (true) {
        cout << prompt;
        if (cin >> num && num >= 0) {
            cin.ignore(1000, '\n');
            return num;
        }
        cout << "Invalid price, please enter 0 or more.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string getText(string prompt) {
    string text;
    while (true) {
        cout << prompt;
        if (!getline(cin, text)) {
            return "";
        }
        if (text != "") {
            return text;
        }
        cout << "Please enter something.\n";
    }
}

string toLower(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = text[i] + 32;
        }
    }
    return text;
}
