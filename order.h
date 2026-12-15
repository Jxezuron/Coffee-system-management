#ifndef ORDER_H
#define ORDER_H

#include "inventory.h"
#include "stack.h"
#include <string>
using namespace std;

const int MAX_ORDERS = 200;
const int MAX_LINES = 10;

struct OrderLine {
    int itemId;
    string itemName;
    string size;
    int qty;
    double price;
    double lineTotal;
};

struct Order {
    int orderId;
    string customer;
    string cashier;
    OrderLine lines[MAX_LINES];
    int lineCount;
    double total;
    double paid;
    double change;
    string status; // "Paid" or "Cancelled"
};

void setupOrders(Order orders[], int &orderCount, int &nextOrderId, OrderStack &recentStack);
int findOrderById(Order orders[], int orderCount, int orderId);

// Bubble Sort helpers used inside viewOrders
void sortOrdersById(Order orders[], int orderCount);
void sortOrdersByTotal(Order orders[], int orderCount);

// Order & Stack operations (no tax)
void printCheck(Order order);
void createOrder(
    Order orders[],
    int &orderCount,
    int &nextOrderId,
    CoffeeItem items[],
    int itemCount,
    string cashierName,
    OrderStack &recentStack
);
void viewOrders(Order orders[], int orderCount);
void showCheckById(Order orders[], int orderCount);
void viewRecentStack(Order orders[], int orderCount, OrderStack &recentStack);
void undoLastOrder(Order orders[], int orderCount, CoffeeItem items[], int itemCount, OrderStack &recentStack);

void orderMenu(
    Order orders[],
    int &orderCount,
    int &nextOrderId,
    CoffeeItem items[],
    int itemCount,
    string cashierName,
    OrderStack &recentStack
);

#endif
