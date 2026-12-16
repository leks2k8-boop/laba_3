#ifndef STACK_H
#define STACK_H

typedef struct my_stack {
    int data;
    struct my_stack* next;
} my_stack;

my_stack* stack_push(my_stack* top, int value);
my_stack* stack_pop(my_stack*);
int stack_top(my_stack*);
int stack_is_empty(my_stack*);
int stack_length(my_stack*);
void stack_reverse(my_stack**);
void stack_clear_pool(void);

#endif // STACK
