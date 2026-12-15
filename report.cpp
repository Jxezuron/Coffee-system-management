#include "report.h"
#include "utils.h"
#include <iostream>
#include <iomanip>

using namespace std;

// Bubble Sort top-selling drinks (highest cups sold first)
void sortSalesByCups(SalesRow rows[], int rowCount) {
    for (int i = 0; i < rowCount - 1; i++) {
        for (int j = 0; j < rowCount - i - 1; j++) {
            if (rows[j].cupsSold < rows[j + 1].cupsSold) {
                SalesRow temp = rows[j];
                rows[j] = rows[j + 1];
                rows[j + 1] = temp;
            }
        }
    }
}

void dailySalesReport(Order orders[], int orderCount) {
    int paidOrders = 0;
    int cancelledOrders = 0;
    int totalCups = 0;
    double totalRevenue = 0;

    SalesRow rows[MAX_ITEMS];
    int rowCount = 0;

    for (int i = 0; i < orderCount; i++) {
        if (orders[i].status == "Cancelled") {
            cancelledOrders++;
            continue;
        }

        paidOrders++;
        totalRevenue += orders[i].total;

        for (int j = 0; j < orders[i].lineCount; j++) {
            OrderLine line = orders[i].lines[j];
            totalCups += line.qty;

            int found = -1;
            for (int k = 0; k < rowCount; k++) {
                if (rows[k].itemId == line.itemId) {
                    found = k;
                    break;
                }
            }

            if (found != -1) {
                rows[found].cupsSold += line.qty;
                rows[found].moneyMade += line.lineTotal;
            } else {
                rows[rowCount++] = {line.itemId, line.itemName, line.qty, line.lineTotal};
            }
        }
    }

    cout << "\n==============================================\n";
    cout << "              DAILY SALES REPORT              \n";
    cout << "==============================================\n";
    cout << "Paid Orders      : " << paidOrders << "\n";
    cout << "Cancelled Orders : " << cancelledOrders << "\n";
    cout << "Total Cups Sold  : " << totalCups << "\n";
    cout << "Total Sales ($)  : $" << fixed << setprecision(2) << totalRevenue << "\n";
    cout << "==============================================\n";

    if (rowCount > 0) {
        // Automatically Bubble Sort drinks from best-selling to least-selling
        sortSalesByCups(rows, rowCount);

        cout << "\nBest Selling Drinks (Bubble Sorted):\n";
        cout << left << setw(6) << "ID"
             << setw(18) << "Coffee Name"
             << setw(12) << "Cups Sold"
             << setw(12) << "Sales($)" << "\n";
        cout << "----------------------------------------------\n";
        for (int i = 0; i < rowCount; i++) {
            cout << left << setw(6) << rows[i].itemId
                 << setw(18) << rows[i].itemName
                 << setw(12) << rows[i].cupsSold
                 << "$" << fixed << setprecision(2) << rows[i].moneyMade << "\n";
        }
    }
}

void inventoryReport(CoffeeItem items[], int itemCount) {
    int totalUnits = 0;
    int lowItems = 0;
    double totalStockValue = 0;

    CoffeeItem copyList[MAX_ITEMS];
    for (int i = 0; i < itemCount; i++) {
        copyList[i] = items[i];
        totalUnits += items[i].stock;
        totalStockValue += items[i].stock * items[i].price;
        if (items[i].stock <= items[i].lowLimit) {
            lowItems++;
        }
    }

    cout << "\n==============================================\n";
    cout << "               INVENTORY REPORT               \n";
    cout << "==============================================\n";
    cout << "Total Menu Drinks   : " << itemCount << "\n";
    cout << "Total Stock Units   : " << totalUnits << "\n";
    cout << "Low/Out of Stock    : " << lowItems << "\n";
    cout << "Total Stock Value   : $" << fixed << setprecision(2) << totalStockValue << "\n";
    cout << "==============================================\n";

    // Automatically Bubble Sort from lowest stock to highest stock
    sortItemsByStock(copyList, itemCount);
    printItemTable(copyList, itemCount);
}

void reportMenu(Order orders[], int orderCount, CoffeeItem items[], int itemCount) {
    while (true) {
        cout << "\n--- Reports ---\n";
        cout << "1. Daily Sales Report\n";
        cout << "2. Inventory & Low Stock Report\n";
        cout << "3. Show Both Reports\n";
        cout << "0. Back\n";

        int choice = getInt("Choice: ");
        if (choice == 0) break;

        if (choice == 1) {
            dailySalesReport(orders, orderCount);
        } else if (choice == 2) {
            inventoryReport(items, itemCount);
        } else if (choice == 3) {
            dailySalesReport(orders, orderCount);
            inventoryReport(items, itemCount);
        } else {
            cout << "Invalid choice.\n";
        }
    }
}
