#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

my_stack* stack_push(my_stack* top, int value) {
    my_stack* last = (my_stack*)malloc(sizeof(my_stack));
    last->data = value;
    last->next = top;
    return last;
}

my_stack* stack_pop(my_stack* top) {
    if (top == NULL) {
        return NULL;
    } else {
        my_stack* previous = top->next;
        free(top);
        return previous;
    }
}

int stack_top(my_stack* top) {
    if (stack_is_empty(top)) {
        return 0;
    }
    return top->data;
}

int stack_is_empty(my_stack* top) {
    return top == NULL;
}

int stack_length(my_stack* top) {
    int len = 0;
    my_stack* temp = NULL;
    while (!stack_is_empty(top)) {
        len++;
        temp = stack_push(temp, stack_top(top));
        top = stack_pop(top);
    }
    while (!stack_is_empty(temp)) {
        top = stack_push(top, stack_top(temp));
        temp = stack_pop(temp);
    }
    return len;
}

void stack_reverse(my_stack** top) {
    if (stack_is_empty(*top)) {
        return;
    }

    my_stack* top_1 = NULL;
    while (!stack_is_empty(*top)) {
        top_1 = stack_push(top_1, stack_top(*top));
        *top = stack_pop(*top);
    }
    *top = top_1;
}
