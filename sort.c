#include "stack.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>

void insertion_sort(my_stack** top) {
    int data, data_new;
    my_stack *place = NULL, *next = NULL, *next_new = NULL;

    if (stack_is_empty(*top)) return;

    while (!stack_is_empty(*top)) {
        data = stack_top(*top);
        *top = stack_pop(*top);

        while (!stack_is_empty(place)) {
            data_new = stack_top(place);
            if (data_new > data) {
                next = stack_push(next, data_new);
                place = stack_pop(place);
            } else {
                break;
            }
        }

        place = stack_push(place, data);

        while (!stack_is_empty(next)) {
            place = stack_push(place, stack_top(next));
            next = stack_pop(next);
        }
    }

    *top = place;
}

my_stack* merge_mini(my_stack* top_1, my_stack* top_2) {
    my_stack* top = NULL;
    while (!stack_is_empty(top_1) || !stack_is_empty(top_2)) {
        if (stack_is_empty(top_2)) {
            top = stack_push(top, stack_top(top_1));
            top_1 = stack_pop(top_1);
        } else if (stack_is_empty(top_1)) {
            top = stack_push(top, stack_top(top_2));
            top_2 = stack_pop(top_2);
        } else {
            if (stack_top(top_1) > stack_top(top_2)) {
                top = stack_push(top, stack_top(top_1));
                top_1 = stack_pop(top_1);
            } else {
                top = stack_push(top, stack_top(top_2));
                top_2 = stack_pop(top_2);
            }
        }
    }
    stack_reverse(&top);
    return top;
}

my_stack* merge_sort(my_stack* top) {
    my_stack *top_1 = NULL, *top_2 = NULL, *top_3 = NULL;
    if (stack_is_empty(top)) {
        return top;
    }

    int toggle = 0;
    while (!stack_is_empty(top)) {
        if (toggle == 0) {
            top_1 = stack_push(top_1, stack_top(top));
            toggle = 1;
        } else {
            top_2 = stack_push(top_2, stack_top(top));
            toggle = 0;
        }
        top = stack_pop(top);
    }

    if (stack_is_empty(top_2)) {
        return top_1;
    }

    return merge_mini(merge_sort(top_1), merge_sort(top_2));
}
