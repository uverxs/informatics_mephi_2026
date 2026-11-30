#include "stack.h"
#include "err.h"
#include "sort.h"
#include <stddef.h>

// Вспомогательная функция для вставки узла в отсортированный односвязный список
static Node* sorted_insert(Node* sorted_head, Node* new_node) {
    if (sorted_head == NULL || new_node->value <= sorted_head->value) {
        new_node->next = sorted_head;
        return new_node;
    }

    Node* current = sorted_head;
    while (current->next != NULL && current->next->value < new_node->value) {
        current = current->next;
    }

    new_node->next = current->next;
    current->next = new_node;
    return sorted_head;
}

// 1. Сортировка методом прямого включения (вставками)
Err stack_sort_insertion(Stack* stack) {
    if (stack == NULL) {
        return ERR_ARGUMENT;
    }
    if (stack->size < 2 || stack->top == NULL) {
        return ERR_OK;
    }

    Node* sorted = NULL;
    Node* current = stack->top;

    while (current != NULL) {
        Node* next = current->next;
        sorted = sorted_insert(sorted, current);
        current = next;
    }

    stack->top = sorted;
    return ERR_OK;
}

// Вспомогательная функция: деление списка пополам (алгоритм быстрого и медленного указателей)
static void split_list(Node* source, Node** front_ref, Node** back_ref) {
    Node* slow = source;
    Node* fast = source->next;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    *front_ref = source;
    *back_ref = slow->next;
    slow->next = NULL;
}

// Вспомогательная функция: слияние двух отсортированных списков
static Node* merge_lists(Node* a, Node* b) {
    Node dummy;
    Node* tail = &dummy;
    dummy.next = NULL;

    while (a != NULL && b != NULL) {
        if (a->value <= b->value) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }

    tail->next = (a != NULL) ? a : b;
    return dummy.next;
}

// Рекурсивная сортировка слиянием для узлов списка
static Node* merge_sort_nodes(Node* head) {
    if (head == NULL || head->next == NULL) {
        return head;
    }

    Node* a = NULL;
    Node* b = NULL;

    split_list(head, &a, &b);

    a = merge_sort_nodes(a);
    b = merge_sort_nodes(b);

    return merge_lists(a, b);
}

// 2. Сортировка слиянием
Err stack_sort_merge(Stack* stack) {
    if (stack == NULL) {
        return ERR_ARGUMENT;
    }
    if (stack->size < 2 || stack->top == NULL) {
        return ERR_OK;
    }

    stack->top = merge_sort_nodes(stack->top);
    return ERR_OK;
}