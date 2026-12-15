#ifndef STACK_H
#define STACK_H

const int MAX_STACK = 200;

// Classic LIFO Stack (Last In, First Out) storing Order IDs
struct OrderStack {
    int data[MAX_STACK];
    int top;
};

void initStack(OrderStack &s);
bool isStackEmpty(OrderStack &s);
bool isStackFull(OrderStack &s);
void pushStack(OrderStack &s, int orderId);
int popStack(OrderStack &s);
int peekStack(OrderStack &s);

#endif
