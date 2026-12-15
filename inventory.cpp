#include "inventory.h"
#include "utils.h"
#include <iostream>
#include <iomanip>

using namespace std;

void setupInventory(CoffeeItem items[], int &itemCount) {
    itemCount = 0;
    items[itemCount++] = {103, "Iced Latte", "M", 2.50, 25, 8};
    items[itemCount++] = {101, "Espresso", "S", 1.50, 35, 8};
    items[itemCount++] = {105, "Mocha", "L", 3.25, 5, 8};       // Low stock
    items[itemCount++] = {102, "Americano", "M", 2.00, 30, 8};
    items[itemCount++] = {104, "Cappuccino", "M", 2.75, 4, 8};  // Low stock
    items[itemCount++] = {106, "Matcha Latte", "L", 3.00, 18, 8};
}

int findItemById(CoffeeItem items[], int itemCount, int id) {
    for (int i = 0; i < itemCount; i++) {
        if (items[i].id == id) {
            return i;
        }
    }
    return -1;
}

int countLowStock(CoffeeItem items[], int itemCount) {
    int low = 0;
    for (int i = 0; i < itemCount; i++) {
        if (items[i].stock <= items[i].lowLimit) {
            low++;
        }
    }
    return low;
}

string stockStatus(CoffeeItem item) {
    if (item.stock <= 0) return "OUT OF STOCK";
    if (item.stock <= item.lowLimit) return "LOW STOCK";
    return "OK";
}

// Bubble Sort by ID
void sortItemsById(CoffeeItem items[], int itemCount) {
    for (int i = 0; i < itemCount - 1; i++) {
        for (int j = 0; j < itemCount - i - 1; j++) {
            if (items[j].id > items[j + 1].id) {
                CoffeeItem temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort by Name (A to Z)
void sortItemsByName(CoffeeItem items[], int itemCount) {
    for (int i = 0; i < itemCount - 1; i++) {
        for (int j = 0; j < itemCount - i - 1; j++) {
            if (toLower(items[j].name) > toLower(items[j + 1].name)) {
                CoffeeItem temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort by Price (Low to High)
void sortItemsByPrice(CoffeeItem items[], int itemCount) {
    for (int i = 0; i < itemCount - 1; i++) {
        for (int j = 0; j < itemCount - i - 1; j++) {
            if (items[j].price > items[j + 1].price) {
                CoffeeItem temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort by Stock (Lowest first)
void sortItemsByStock(CoffeeItem items[], int itemCount) {
    for (int i = 0; i < itemCount - 1; i++) {
        for (int j = 0; j < itemCount - i - 1; j++) {
            if (items[j].stock > items[j + 1].stock) {
                CoffeeItem temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

void printItemTable(CoffeeItem items[], int itemCount) {
    if (itemCount == 0) {
        cout << "No items in inventory.\n";
        return;
    }

    cout << "\n------------------------------------------------------------------\n";
    cout << left << setw(6) << "ID"
         << setw(18) << "Coffee Name"
         << setw(6) << "Size"
         << setw(10) << "Price($)"
         << setw(8) << "Stock"
         << setw(14) << "Status" << "\n";
    cout << "------------------------------------------------------------------\n";

    for (int i = 0; i < itemCount; i++) {
        cout << left << setw(6) << items[i].id
             << setw(18) << items[i].name
             << setw(6) << items[i].size
             << "$" << setw(9) << fixed << setprecision(2) << items[i].price
             << setw(8) << items[i].stock
             << setw(14) << stockStatus(items[i]) << "\n";
    }
    cout << "------------------------------------------------------------------\n";
}

void viewInventory(CoffeeItem items[], int itemCount) {
    if (itemCount == 0) {
        cout << "Inventory is empty.\n";
        return;
    }

    cout << "\nView inventory sorted by (Bubble Sort):\n";
    cout << "1. ID   2. Name (A-Z)   3. Price (Low-High)   4. Stock (Low-High)\n";
    int sortChoice = getInt("Sort by: ");

    if (sortChoice == 2) {
        sortItemsByName(items, itemCount);
    } else if (sortChoice == 3) {
        sortItemsByPrice(items, itemCount);
    } else if (sortChoice == 4) {
        sortItemsByStock(items, itemCount);
    } else {
        sortItemsById(items, itemCount);
    }

    printItemTable(items, itemCount);
}

void showLowStock(CoffeeItem items[], int itemCount) {
    CoffeeItem lowList[MAX_ITEMS];
    int lowCount = 0;

    for (int i = 0; i < itemCount; i++) {
        if (items[i].stock <= items[i].lowLimit) {
            lowList[lowCount++] = items[i];
        }
    }

    cout << "\n--- Low Stock Alerts ---\n";
    if (lowCount == 0) {
        cout << "All items have enough stock!\n";
        return;
    }

    // Automatically Bubble Sort low stock items from lowest stock up
    sortItemsByStock(lowList, lowCount);
    printItemTable(lowList, lowCount);
}

void restockItem(CoffeeItem items[], int itemCount) {
    sortItemsByStock(items, itemCount);
    printItemTable(items, itemCount);

    int id = getInt("Enter Coffee ID to restock: ");
    int idx = findItemById(items, itemCount, id);
    if (idx == -1) {
        cout << "Item not found.\n";
        return;
    }

    int addQty = getInt("How many units to add: ");
    if (addQty <= 0) {
        cout << "Amount must be more than 0.\n";
        return;
    }

    items[idx].stock += addQty;
    cout << items[idx].name << " restocked! New stock: " << items[idx].stock << "\n";
}

void addItem(CoffeeItem items[], int &itemCount) {
    if (itemCount >= MAX_ITEMS) {
        cout << "Inventory is full.\n";
        return;
    }

    int id = getInt("New Coffee ID: ");
    if (findItemById(items, itemCount, id) != -1) {
        cout << "This ID already exists.\n";
        return;
    }

    CoffeeItem c;
    c.id = id;
    c.name = getText("Coffee Name: ");
    c.size = getText("Size (S/M/L): ");
    c.price = getDouble("Price ($): ");
    c.stock = getInt("Starting Stock: ");
    if (c.stock < 0) c.stock = 0;
    c.lowLimit = getInt("Low Stock Warning Limit: ");
    if (c.lowLimit < 0) c.lowLimit = 0;

    items[itemCount++] = c;
    sortItemsById(items, itemCount);
    cout << "Added " << c.name << " to menu!\n";
}

void updateItem(CoffeeItem items[], int itemCount) {
    sortItemsById(items, itemCount);
    printItemTable(items, itemCount);

    int id = getInt("Enter Coffee ID to edit: ");
    int idx = findItemById(items, itemCount, id);
    if (idx == -1) {
        cout << "Item not found.\n";
        return;
    }

    items[idx].name = getText("New Name: ");
    items[idx].size = getText("New Size (S/M/L): ");
    items[idx].price = getDouble("New Price ($): ");
    items[idx].stock = getInt("New Stock: ");
    if (items[idx].stock < 0) items[idx].stock = 0;

    cout << "Updated successfully!\n";
}

void deleteItem(CoffeeItem items[], int &itemCount) {
    int id = getInt("Enter Coffee ID to delete: ");
    int idx = findItemById(items, itemCount, id);
    if (idx == -1) {
        cout << "Item not found.\n";
        return;
    }

    string oldName = items[idx].name;
    for (int i = idx; i < itemCount - 1; i++) {
        items[i] = items[i + 1];
    }
    itemCount--;
    cout << "Deleted " << oldName << ".\n";
}

void searchItem(CoffeeItem items[], int itemCount) {
    string key = toLower(getText("Search coffee name: "));
    CoffeeItem matches[MAX_ITEMS];
    int matchCount = 0;

    for (int i = 0; i < itemCount; i++) {
        if (toLower(items[i].name).find(key) != string::npos) {
            matches[matchCount++] = items[i];
        }
    }

    if (matchCount == 0) {
        cout << "No matching coffee found.\n";
    } else {
        // Bubble Sort search results by Name
        sortItemsByName(matches, matchCount);
        printItemTable(matches, matchCount);
    }
}

void inventoryMenu(CoffeeItem items[], int &itemCount) {
    while (true) {
        cout << "\n--- Inventory Tracker ---\n";
        cout << "1. View Inventory\n";
        cout << "2. Check Low Stock (" << countLowStock(items, itemCount) << " alerts)\n";
        cout << "3. Restock Coffee\n";
        cout << "4. Add New Coffee\n";
        cout << "5. Edit Coffee\n";
        cout << "6. Delete Coffee\n";
        cout << "7. Search Coffee\n";
        cout << "0. Back\n";

        int choice = getInt("Choice: ");
        if (choice == 0) break;

        if (choice == 1) viewInventory(items, itemCount);
        else if (choice == 2) showLowStock(items, itemCount);
        else if (choice == 3) restockItem(items, itemCount);
        else if (choice == 4) addItem(items, itemCount);
        else if (choice == 5) updateItem(items, itemCount);
        else if (choice == 6) deleteItem(items, itemCount);
        else if (choice == 7) searchItem(items, itemCount);
        else cout << "Invalid choice.\n";
    }
}
