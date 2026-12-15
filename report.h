#ifndef REPORT_H
#define REPORT_H

#include "inventory.h"
#include "order.h"
#include <string>
using namespace std;

struct SalesRow {
    int itemId;
    string itemName;
    int cupsSold;
    double moneyMade;
};

void sortSalesByCups(SalesRow rows[], int rowCount);
void dailySalesReport(Order orders[], int orderCount);
void inventoryReport(CoffeeItem items[], int itemCount);
void reportMenu(Order orders[], int orderCount, CoffeeItem items[], int itemCount);

#endif
