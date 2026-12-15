#include "staff.h"
#include "utils.h"
#include <iostream>
#include <iomanip>

using namespace std;

void setupSchedule(Shift shifts[], int &shiftCount) {
    shiftCount = 0;
    shifts[shiftCount++] = {1, "Sopheak", "Manager", "Monday", "07:00 - 15:00"};
    shifts[shiftCount++] = {2, "Sophea", "Barista", "Monday", "07:00 - 15:00"};
    shifts[shiftCount++] = {3, "Lihuy", "Cashier", "Monday", "14:00 - 21:00"};
    shifts[shiftCount++] = {4, "Seyha", "Barista", "Tuesday", "07:00 - 15:00"};
    shifts[shiftCount++] = {5, "Phaya", "Cashier", "Wednesday", "14:00 - 21:00"};
}

int findShiftById(Shift shifts[], int shiftCount, int id) {
    for (int i = 0; i < shiftCount; i++) {
        if (shifts[i].id == id) {
            return i;
        }
    }
    return -1;
}

// Bubble Sort shifts by ID
void sortShiftsById(Shift shifts[], int shiftCount) {
    for (int i = 0; i < shiftCount - 1; i++) {
        for (int j = 0; j < shiftCount - i - 1; j++) {
            if (shifts[j].id > shifts[j + 1].id) {
                Shift temp = shifts[j];
                shifts[j] = shifts[j + 1];
                shifts[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort shifts by Staff Name (A-Z)
void sortShiftsByName(Shift shifts[], int shiftCount) {
    for (int i = 0; i < shiftCount - 1; i++) {
        for (int j = 0; j < shiftCount - i - 1; j++) {
            if (toLower(shifts[j].staffName) > toLower(shifts[j + 1].staffName)) {
                Shift temp = shifts[j];
                shifts[j] = shifts[j + 1];
                shifts[j + 1] = temp;
            }
        }
    }
}

void printShiftTable(Shift shifts[], int shiftCount) {
    if (shiftCount == 0) {
        cout << "No shifts scheduled.\n";
        return;
    }

    cout << "\n------------------------------------------------------------------\n";
    cout << left << setw(6) << "ID"
         << setw(16) << "Staff Name"
         << setw(12) << "Role"
         << setw(12) << "Day"
         << setw(18) << "Hours" << "\n";
    cout << "------------------------------------------------------------------\n";

    for (int i = 0; i < shiftCount; i++) {
        cout << left << setw(6) << shifts[i].id
             << setw(16) << shifts[i].staffName
             << setw(12) << shifts[i].role
             << setw(12) << shifts[i].day
             << setw(18) << shifts[i].hours << "\n";
    }
    cout << "------------------------------------------------------------------\n";
}

void viewSchedule(Shift shifts[], int shiftCount) {
    if (shiftCount == 0) {
        cout << "Schedule is empty.\n";
        return;
    }

    cout << "\nView schedule sorted by (Bubble Sort):\n";
    cout << "1. Shift ID   2. Staff Name (A-Z)\n";
    int sortChoice = getInt("Sort by: ");

    if (sortChoice == 2) {
        sortShiftsByName(shifts, shiftCount);
    } else {
        sortShiftsById(shifts, shiftCount);
    }

    printShiftTable(shifts, shiftCount);
}

void addShift(Shift shifts[], int &shiftCount) {
    if (shiftCount >= MAX_SHIFTS) {
        cout << "Schedule is full.\n";
        return;
    }

    int id = getInt("Shift ID: ");
    if (findShiftById(shifts, shiftCount, id) != -1) {
        cout << "Shift ID already exists.\n";
        return;
    }

    Shift s;
    s.id = id;
    s.staffName = getText("Staff Name: ");
    s.role = getText("Role (Barista/Cashier/Manager): ");
    s.day = getText("Day (e.g. Monday): ");
    s.hours = getText("Shift Hours (e.g. 07:00 - 15:00): ");

    shifts[shiftCount++] = s;
    sortShiftsById(shifts, shiftCount);
    cout << "Shift added for " << s.staffName << "!\n";
}

void editShift(Shift shifts[], int shiftCount) {
    sortShiftsById(shifts, shiftCount);
    printShiftTable(shifts, shiftCount);

    int id = getInt("Enter Shift ID to edit: ");
    int idx = findShiftById(shifts, shiftCount, id);
    if (idx == -1) {
        cout << "Shift not found.\n";
        return;
    }

    shifts[idx].staffName = getText("New Staff Name: ");
    shifts[idx].role = getText("New Role: ");
    shifts[idx].day = getText("New Day: ");
    shifts[idx].hours = getText("New Hours: ");
    cout << "Shift updated!\n";
}

void deleteShift(Shift shifts[], int &shiftCount) {
    int id = getInt("Enter Shift ID to delete: ");
    int idx = findShiftById(shifts, shiftCount, id);
    if (idx == -1) {
        cout << "Shift not found.\n";
        return;
    }

    for (int i = idx; i < shiftCount - 1; i++) {
        shifts[i] = shifts[i + 1];
    }
    shiftCount--;
    cout << "Shift deleted.\n";
}

void searchSchedule(Shift shifts[], int shiftCount) {
    string key = toLower(getText("Search staff name or day: "));
    Shift matches[MAX_SHIFTS];
    int matchCount = 0;

    for (int i = 0; i < shiftCount; i++) {
        if (toLower(shifts[i].staffName).find(key) != string::npos ||
            toLower(shifts[i].day).find(key) != string::npos) {
            matches[matchCount++] = shifts[i];
        }
    }

    if (matchCount == 0) {
        cout << "No matching shifts found.\n";
    } else {
        // Bubble Sort search results by Staff Name
        sortShiftsByName(matches, matchCount);
        printShiftTable(matches, matchCount);
    }
}

void staffMenu(Shift shifts[], int &shiftCount) {
    while (true) {
        cout << "\n--- Staff Scheduler ---\n";
        cout << "1. View Schedule\n";
        cout << "2. Add Shift\n";
        cout << "3. Edit Shift\n";
        cout << "4. Delete Shift\n";
        cout << "5. Search Schedule\n";
        cout << "0. Back\n";

        int choice = getInt("Choice: ");
        if (choice == 0) break;

        if (choice == 1) viewSchedule(shifts, shiftCount);
        else if (choice == 2) addShift(shifts, shiftCount);
        else if (choice == 3) editShift(shifts, shiftCount);
        else if (choice == 4) deleteShift(shifts, shiftCount);
        else if (choice == 5) searchSchedule(shifts, shiftCount);
        else cout << "Invalid choice.\n";
    }
}
