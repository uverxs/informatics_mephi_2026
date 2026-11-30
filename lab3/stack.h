#ifndef STACK_H
#define STACK_H

#include "err.h"

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct Stack {
    int size;
    Node *top;
} Stack;

Err create_stack(Stack *stack);
Err push(Stack *s, int value);
Err pop(Stack *s);
Err top(const Stack *s, int *top);
void print_stack(const Stack* stack);
void free_stack(Stack *s);

#endif
