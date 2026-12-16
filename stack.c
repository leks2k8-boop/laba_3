#include "stack.h"
#include <stdlib.h>
#include <stdio.h>

static my_stack* top_1 = NULL;

my_stack* stack_push(my_stack* top, int value) {
    my_stack* last;
    if (top_1 != NULL) {
        last = top_1;
        top_1 = top_1->next;
    } else {
        last = (my_stack*)malloc(sizeof(my_stack));
    }
    last->data = value;
    last->next = top;
    return last;
}

my_stack* stack_pop(my_stack* top) {
    if (top == NULL) {
        return NULL;
    } else {
        my_stack* previous = top->next;
        top->next = top_1;
        top_1 = top;
        return previous;
    }
}

void stack_clear_pool(void) {
    my_stack* previous;
    while (top_1 != NULL) {
        previous = top_1;
        top_1 = top_1->next;
        free(previous);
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

    my_stack* temp = NULL;
    while (!stack_is_empty(*top)) {
        temp = stack_push(temp, stack_top(*top));
        *top = stack_pop(*top);
    }
    *top = temp;
}
