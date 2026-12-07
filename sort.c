#include "stack.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>

my_stack* insertion_sort(my_stack* top) {
    int len, data, data_new, left, j;
    my_stack *place, *next, *next_new;

    len = stack_length(top);
    if (len < 2) return top;

    for (int i = 1; i < len; i++) {
        left = i;
        place = go_to(top, i, len);
        next = place->next;
        data = place->data;

        next_new = next;
        j = i;

        while (next_new != NULL) {
            data_new = next_new->data;
            if (data_new > data) {
                j--;
                left = j;
                next_new = next_new->next;
            } else {
                break;
            }
        }

        switch_replace(left, i, place);
    }

    return top;
}
