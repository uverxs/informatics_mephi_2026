#ifndef SORT_H
#define SORT_H

#include "stack.h"
#include "err.h"

Err stack_sort_insertion(Stack* stack);
Err stack_sort_merge(Stack* stack);

#endif