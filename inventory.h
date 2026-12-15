#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
using namespace std;

const int MAX_ITEMS = 100;

struct CoffeeItem {
    int id;
    string name;
    string size;
    double price;
    int stock;
    int lowLimit;
};

void setupInventory(CoffeeItem items[], int &itemCount);
int findItemById(CoffeeItem items[], int itemCount, int id);
int countLowStock(CoffeeItem items[], int itemCount);
string stockStatus(CoffeeItem item);

// Bubble Sort helpers used inside display/report functions
void sortItemsById(CoffeeItem items[], int itemCount);
void sortItemsByName(CoffeeItem items[], int itemCount);
void sortItemsByPrice(CoffeeItem items[], int itemCount);
void sortItemsByStock(CoffeeItem items[], int itemCount);

// Inventory actions
void printItemTable(CoffeeItem items[], int itemCount);
void viewInventory(CoffeeItem items[], int itemCount);
void showLowStock(CoffeeItem items[], int itemCount);
void restockItem(CoffeeItem items[], int itemCount);
void addItem(CoffeeItem items[], int &itemCount);
void updateItem(CoffeeItem items[], int itemCount);
void deleteItem(CoffeeItem items[], int &itemCount);
void searchItem(CoffeeItem items[], int itemCount);

void inventoryMenu(CoffeeItem items[], int &itemCount);

#endif
