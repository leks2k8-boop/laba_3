    #include "stack.h"
    #include "sort.h"
    #include <stdio.h>
    #include <stdlib.h>

    void insertion_sort(my_stack* top) {
        int len, data, data_new, left, j;
        my_stack *place, *next, *next_new;

        len = stack_length(top);
        if (len < 2) return;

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
    }

    my_stack* merge_mini(my_stack* top_1, my_stack* top_2) {
        my_stack* top = NULL;
        while (top_1 != NULL || top_2 != NULL) {
            if (top_2 == NULL) {
                top = stack_push(top, top_1 -> data);
                top_1 = stack_pop(top_1);
            }
            else if (top_1 == NULL) {
                top = stack_push(top, top_2 -> data);
                top_2 = stack_pop(top_2);
            }
            else {
                if (top_1 -> data > top_2 -> data) {
                    top = stack_push(top, top_1 -> data);
                    top_1 = stack_pop(top_1);
                }
                else {
                    top = stack_push(top, top_2 -> data);
                    top_2 = stack_pop(top_2);
                }
            }
        }
        stack_reverse(top);
        return top;
    }

    my_stack* merge_sort(my_stack* top) {
        int len = stack_length(top);
        my_stack *top_1 , *top_2, *top_3;
        if (len <= 1) {
            return top;
        }
        else {
            top_3 = go_to(top, len/2, len);
            top_1 = top_3 -> next;
            top_3 -> next = NULL;
            top_2 = top;
            return merge_mini(merge_sort(top_1),merge_sort(top_2));
        }



    }
