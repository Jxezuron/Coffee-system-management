#include "order.h"
#include "utils.h"
#include <iostream>
#include <iomanip>

using namespace std;

void setupOrders(Order orders[], int &orderCount, int &nextOrderId, OrderStack &recentStack) {
    orderCount = 0;
    nextOrderId = 1001;
    initStack(recentStack);

    // Sample Order 1
    Order o1;
    o1.orderId = nextOrderId++;
    o1.customer = "Nita";
    o1.cashier = "dara";
    o1.lineCount = 2;
    o1.lines[0] = {101, "Espresso", "S", 2, 1.50, 3.00};
    o1.lines[1] = {103, "Iced Latte", "M", 1, 2.50, 2.50};
    o1.total = 5.50;
    o1.paid = 10.00;
    o1.change = 4.50;
    o1.status = "Paid";
    orders[orderCount++] = o1;
    pushStack(recentStack, o1.orderId);

    // Sample Order 2
    Order o2;
    o2.orderId = nextOrderId++;
    o2.customer = "Vanna";
    o2.cashier = "sokha";
    o2.lineCount = 1;
    o2.lines[0] = {105, "Mocha", "L", 2, 3.25, 6.50};
    o2.total = 6.50;
    o2.paid = 10.00;
    o2.change = 3.50;
    o2.status = "Paid";
    orders[orderCount++] = o2;
    pushStack(recentStack, o2.orderId);
}

int findOrderById(Order orders[], int orderCount, int orderId) {
    for (int i = 0; i < orderCount; i++) {
        if (orders[i].orderId == orderId) {
            return i;
        }
    }
    return -1;
}

// Bubble Sort orders by ID
void sortOrdersById(Order orders[], int orderCount) {
    for (int i = 0; i < orderCount - 1; i++) {
        for (int j = 0; j < orderCount - i - 1; j++) {
            if (orders[j].orderId > orders[j + 1].orderId) {
                Order temp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort orders by Total Price (High to Low)
void sortOrdersByTotal(Order orders[], int orderCount) {
    for (int i = 0; i < orderCount - 1; i++) {
        for (int j = 0; j < orderCount - i - 1; j++) {
            if (orders[j].total < orders[j + 1].total) {
                Order temp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = temp;
            }
        }
    }
}

void printCheck(Order order) {
    cout << "\n========================================\n";
    cout << "          COFFEE SHOP CHECK             \n";
    cout << "========================================\n";
    cout << "Order #  : " << order.orderId << "\n";
    cout << "Customer : " << order.customer << "\n";
    cout << "Cashier  : " << order.cashier << "\n";
    cout << "Status   : " << order.status << "\n";
    cout << "----------------------------------------\n";
    cout << left << setw(18) << "Item"
         << setw(6) << "Qty"
         << setw(8) << "Price"
         << setw(8) << "Amount" << "\n";
    cout << "----------------------------------------\n";

    for (int i = 0; i < order.lineCount; i++) {
        string label = order.lines[i].itemName + "(" + order.lines[i].size + ")";
        cout << left << setw(18) << label
             << setw(6) << order.lines[i].qty
             << "$" << setw(7) << fixed << setprecision(2) << order.lines[i].price
             << "$" << setw(7) << fixed << setprecision(2) << order.lines[i].lineTotal << "\n";
    }

    cout << "----------------------------------------\n";
    cout << "TOTAL  : $" << fixed << setprecision(2) << order.total << "\n";
    cout << "Paid   : $" << fixed << setprecision(2) << order.paid << "\n";
    cout << "Change : $" << fixed << setprecision(2) << order.change << "\n";
    cout << "========================================\n";
}

void createOrder(
    Order orders[],
    int &orderCount,
    int &nextOrderId,
    CoffeeItem items[],
    int itemCount,
    string cashierName,
    OrderStack &recentStack
) {
    if (orderCount >= MAX_ORDERS) {
        cout << "Order list is full.\n";
        return;
    }

    Order newOrder;
    newOrder.orderId = nextOrderId;
    newOrder.customer = getText("Customer Name: ");
    newOrder.cashier = cashierName;
    newOrder.lineCount = 0;
    newOrder.total = 0;

    // Bubble sort menu by ID before displaying to cashier
    sortItemsById(items, itemCount);

    while (newOrder.lineCount < MAX_LINES) {
        printItemTable(items, itemCount);
        int id = getInt("Enter Coffee ID (0 to finish): ");
        if (id == 0) break;

        int idx = findItemById(items, itemCount, id);
        if (idx == -1) {
            cout << "Coffee ID not found.\n";
            continue;
        }
        if (items[idx].stock <= 0) {
            cout << "Sorry, " << items[idx].name << " is out of stock.\n";
            continue;
        }

        int qty = getInt("Quantity: ");
        if (qty <= 0 || qty > items[idx].stock) {
            cout << "Invalid quantity. Available stock: " << items[idx].stock << "\n";
            continue;
        }

        items[idx].stock -= qty;

        OrderLine line;
        line.itemId = items[idx].id;
        line.itemName = items[idx].name;
        line.size = items[idx].size;
        line.qty = qty;
        line.price = items[idx].price;
        line.lineTotal = qty * items[idx].price;

        newOrder.lines[newOrder.lineCount++] = line;
        newOrder.total += line.lineTotal;

        cout << "Added " << qty << " x " << items[idx].name << ".\n";
        if (items[idx].stock <= items[idx].lowLimit) {
            cout << "Warning: " << items[idx].name << " is now low on stock ("
                 << items[idx].stock << " left)!\n";
        }

        string more = toLower(getText("Add more drinks? (y/n): "));
        if (more != "y") break;
    }

    if (newOrder.lineCount == 0) {
        cout << "Order cancelled (no drinks selected).\n";
        return;
    }

    cout << "\nTotal Price: $" << fixed << setprecision(2) << newOrder.total << "\n";
    double paid = 0;
    while (true) {
        paid = getDouble("Cash Received ($): ");
        if (paid >= newOrder.total) break;
        cout << "Not enough cash! Need $" << fixed << setprecision(2) << newOrder.total << "\n";
    }

    newOrder.paid = paid;
    newOrder.change = paid - newOrder.total;
    newOrder.status = "Paid";

    nextOrderId++;
    orders[orderCount++] = newOrder;

    // Push completed order onto LIFO Stack
    pushStack(recentStack, newOrder.orderId);

    printCheck(newOrder);
}

void viewOrders(Order orders[], int orderCount) {
    if (orderCount == 0) {
        cout << "No orders yet.\n";
        return;
    }

    cout << "\nView orders sorted by (Bubble Sort):\n";
    cout << "1. Order ID   2. Total Price (High to Low)\n";
    int sortChoice = getInt("Sort by: ");

    if (sortChoice == 2) {
        sortOrdersByTotal(orders, orderCount);
    } else {
        sortOrdersById(orders, orderCount);
    }

    cout << "\n--------------------------------------------------------------\n";
    cout << left << setw(10) << "Order #"
         << setw(16) << "Customer"
         << setw(12) << "Cashier"
         << setw(12) << "Total($)"
         << setw(12) << "Status" << "\n";
    cout << "--------------------------------------------------------------\n";

    for (int i = 0; i < orderCount; i++) {
        cout << left << setw(10) << orders[i].orderId
             << setw(16) << orders[i].customer
             << setw(12) << orders[i].cashier
             << "$" << setw(11) << fixed << setprecision(2) << orders[i].total
             << setw(12) << orders[i].status << "\n";
    }
    cout << "--------------------------------------------------------------\n";
}

void showCheckById(Order orders[], int orderCount) {
    int id = getInt("Enter Order # to print check: ");
    int idx = findOrderById(orders, orderCount, id);
    if (idx == -1) {
        cout << "Order not found.\n";
        return;
    }
    printCheck(orders[idx]);
}

// Show active orders from newest to oldest using Stack (LIFO)
void viewRecentStack(Order orders[], int orderCount, OrderStack &recentStack) {
    if (isStackEmpty(recentStack)) {
        cout << "Recent order stack is empty.\n";
        return;
    }

    cout << "\n--- Recent Orders (Stack LIFO: Newest First) ---\n";
    cout << "Top of Stack -> Order #" << peekStack(recentStack) << "\n";
    cout << "--------------------------------------------------------------\n";
    cout << left << setw(10) << "Order #"
         << setw(16) << "Customer"
         << setw(12) << "Total($)"
         << setw(12) << "Status" << "\n";
    cout << "--------------------------------------------------------------\n";

    for (int i = recentStack.top; i >= 0; i--) {
        int idx = findOrderById(orders, orderCount, recentStack.data[i]);
        if (idx != -1) {
            cout << left << setw(10) << orders[idx].orderId
                 << setw(16) << orders[idx].customer
                 << "$" << setw(11) << fixed << setprecision(2) << orders[idx].total
                 << setw(12) << orders[idx].status << "\n";
        }
    }
    cout << "--------------------------------------------------------------\n";
}

// Pop most recent order from Stack (LIFO Undo) and return stock
void undoLastOrder(Order orders[], int orderCount, CoffeeItem items[], int itemCount, OrderStack &recentStack) {
    if (isStackEmpty(recentStack)) {
        cout << "Nothing to undo! Order stack is empty.\n";
        return;
    }

    int lastOrderId = popStack(recentStack);
    int idx = findOrderById(orders, orderCount, lastOrderId);
    if (idx == -1) {
        cout << "Could not find order.\n";
        return;
    }

    for (int i = 0; i < orders[idx].lineCount; i++) {
        int itemIdx = findItemById(items, itemCount, orders[idx].lines[i].itemId);
        if (itemIdx != -1) {
            items[itemIdx].stock += orders[idx].lines[i].qty;
        }
    }

    orders[idx].status = "Cancelled";
    cout << "Undid last Order #" << lastOrderId << " (popped from Stack) and restored stock!\n";
}

void orderMenu(
    Order orders[],
    int &orderCount,
    int &nextOrderId,
    CoffeeItem items[],
    int itemCount,
    string cashierName,
    OrderStack &recentStack
) {
    while (true) {
        cout << "\n--- Order Management ---\n";
        cout << "1. New Order & Print Check\n";
        cout << "2. View All Orders\n";
        cout << "3. Reprint Order Check\n";
        cout << "4. View Recent Orders (Stack LIFO)\n";
        cout << "5. Undo Last Order (Stack Pop)\n";
        cout << "0. Back\n";

        int choice = getInt("Choice: ");
        if (choice == 0) break;

        if (choice == 1) createOrder(orders, orderCount, nextOrderId, items, itemCount, cashierName, recentStack);
        else if (choice == 2) viewOrders(orders, orderCount);
        else if (choice == 3) showCheckById(orders, orderCount);
        else if (choice == 4) viewRecentStack(orders, orderCount, recentStack);
        else if (choice == 5) undoLastOrder(orders, orderCount, items, itemCount, recentStack);
        else cout << "Invalid choice.\n";
    }
}
