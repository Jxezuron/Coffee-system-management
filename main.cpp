#include "auth.h"
#include "inventory.h"
#include "order.h"
#include "report.h"
#include "stack.h"
#include "staff.h"
#include "utils.h"
#include <iostream>

using namespace std;

int main() {
    User users[MAX_USERS];
    int userCount = 0;
    setupUsers(users, userCount);

    CoffeeItem items[MAX_ITEMS];
    int itemCount = 0;
    setupInventory(items, itemCount);

    Order orders[MAX_ORDERS];
    int orderCount = 0;
    int nextOrderId = 1001;
    OrderStack recentStack;
    setupOrders(orders, orderCount, nextOrderId, recentStack);

    Shift shifts[MAX_SHIFTS];
    int shiftCount = 0;
    setupSchedule(shifts, shiftCount);

    while (true) {
        int userIndex = login(users, userCount);
        if (userIndex == -1) {
            cout << "Goodbye!\n";
            return 0;
        }

        bool active = true;
        while (active) {
            User current = users[userIndex];
            int lowAlerts = countLowStock(items, itemCount);

            cout << "\n======================================\n";
            cout << "      COFFEE MANAGEMENT SYSTEM        \n";
            cout << "======================================\n";
            cout << "User: " << current.username << " (" << current.role << ")\n";
            if (lowAlerts > 0) {
                cout << "Notice: " << lowAlerts << " item(s) are LOW ON STOCK!\n";
            }
            cout << "--------------------------------------\n";

            // Staff role: restricted menu
            if (current.role == "Staff") {
                cout << "1. Order Check Out\n";
                cout << "2. Inventory Tracker\n";
                cout << "3. Switch Account\n";
                cout << "4. Logout\n";
                cout << "0. Exit\n";
                cout << "======================================\n";

                int choice = getInt("Choice: ");

                if (choice == 1) {
                    orderMenu(orders, orderCount, nextOrderId, items, itemCount, current.username, recentStack);
                } else if (choice == 2) {
                    inventoryMenu(items, itemCount);
                } else if (choice == 3) {
                    userIndex = switchAccount(users, userCount, userIndex);
                } else if (choice == 4) {
                    cout << "Logged out.\n";
                    active = false;
                } else if (choice == 0) {
                    cout << "Goodbye!\n";
                    return 0;
                } else {
                    cout << "Invalid choice. Staff can only choose 0 - 4.\n";
                }
            }
            // Admin role: full access menu
            else {
                cout << "1. Order Check Out\n";
                cout << "2. Inventory Tracker\n";
                cout << "3. Staff Scheduler\n";
                cout << "4. Reports (Sales & Inventory)\n";
                cout << "5. User Accounts\n";
                cout << "6. Switch Account\n";
                cout << "7. Logout\n";
                cout << "0. Exit\n";
                cout << "======================================\n";

                int choice = getInt("Choice: ");

                if (choice == 1) {
                    orderMenu(orders, orderCount, nextOrderId, items, itemCount, current.username, recentStack);
                } else if (choice == 2) {
                    inventoryMenu(items, itemCount);
                } else if (choice == 3) {
                    staffMenu(shifts, shiftCount);
                } else if (choice == 4) {
                    reportMenu(orders, orderCount, items, itemCount);
                } else if (choice == 5) {
                    userMenu(users, userCount, current);
                    userIndex = findUser(users, userCount, current.username);
                } else if (choice == 6) {
                    userIndex = switchAccount(users, userCount, userIndex);
                } else if (choice == 7) {
                    cout << "Logged out.\n";
                    active = false;
                } else if (choice == 0) {
                    cout << "Goodbye!\n";
                    return 0;
                } else {
                    cout << "Invalid choice.\n";
                }
            }
        }
    }
}
