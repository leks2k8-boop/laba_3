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
    while (!stack_is_empty(top)) {
        len++;
        top = top -> next;
    }
    return len;
}

my_stack* go_to(my_stack* top, int n, int len) {
    for (int i = 0; i < len-1-n; i++) {
        top = top -> next;
    }
    return top;
}

void switch_replace(int left, int right, my_stack *top) {
    if (left >= right || top == NULL) {
        return;
    }

    my_stack *top_up = top, *top_down = top;
    int copy_data = top->data;

    for (int i = 0; i < right - left; i++) {
        top_up = top_down;
        if (top_up->next == NULL) break;
        top_down = top_up->next;
        top_up->data = top_down->data;
    }
    top_down->data = copy_data;
}

