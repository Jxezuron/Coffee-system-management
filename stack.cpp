#include "stack.h"
#include <iostream>

using namespace std;

void initStack(OrderStack &s) {
    s.top = -1;
}

bool isStackEmpty(OrderStack &s) {
    return s.top == -1;
}

bool isStackFull(OrderStack &s) {
    return s.top == MAX_STACK - 1;
}

void pushStack(OrderStack &s, int orderId) {
    if (isStackFull(s)) {
        cout << "Order stack is full!\n";
        return;
    }
    s.top++;
    s.data[s.top] = orderId;
}

int popStack(OrderStack &s) {
    if (isStackEmpty(s)) {
        return -1;
    }
    int value = s.data[s.top];
    s.top--;
    return value;
}

int peekStack(OrderStack &s) {
    if (isStackEmpty(s)) {
        return -1;
    }
    return s.data[s.top];
}
