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
    }
    else {
        my_stack* previous = top->next;
        free(top);
        return previous;
    }
}

int stack_top(my_stack* top) {
    return top->data;
}

int stack_is_empty(my_stack* top) {
    return top == NULL;
}
