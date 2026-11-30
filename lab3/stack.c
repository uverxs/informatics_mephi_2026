#include "stack.h"
#include "err.h"
#include <stdio.h>
#include <stdlib.h>

Err create_stack(Stack* stack) {
    if (stack == NULL) {
        return ERR_ARGUMENT;
    }
    stack->size = 0;
    stack->top = NULL;
    return ERR_OK;
}

Err push(Stack* s, int value) {
    if (s == NULL) {
        return ERR_ARGUMENT;
    }

    Node* node = malloc(sizeof(Node));
    if (node == NULL) {
        return ERR_ALLOC;
    }

    node->value = value;
    node->next = s->top;
    s->top = node;
    s->size++;
    return ERR_OK;
}

Err pop(Stack* s) {
    if (s == NULL || s->top == NULL) {
        return ERR_ARGUMENT;
    }

    Node* temp = s->top;
    s->top = s->top->next;
    free(temp);
    s->size--;
    return ERR_OK;
}

Err top(const Stack* s, int* top) {
    if (s == NULL || s->top == NULL) {
        return ERR_ARGUMENT;
    }
    *top = s->top->value;
    return ERR_OK;
}

void free_stack(Stack* s) {
    if (s == NULL) {
        return;
    }
    Node* current = s->top;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    s->top = NULL;
    s->size = 0;
}

void print_stack(const Stack* stack) {
    if (stack == NULL || stack->top == NULL) {
        printf("Стек пуст\n");
        return;
    }

    Node* current = stack->top;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}