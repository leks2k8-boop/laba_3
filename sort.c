#include "stack.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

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


void check_time(my_stack* top) {
    LARGE_INTEGER start_time_1, end_time_1, frequency_1, start_time_2, end_time_2, frequency_2;
    double elapsed_ms;

    QueryPerformanceFrequency(&frequency_1);
    QueryPerformanceCounter(&start_time_1);

    insertion_sort(top);
    QueryPerformanceCounter(&end_time_1);
    elapsed_ms = (double)(end_time_1.QuadPart - start_time_1.QuadPart)/ frequency_1.QuadPart;
    printf("Время выполнения: %.9f секунд\n", elapsed_ms);

    QueryPerformanceFrequency(&frequency_2);
    QueryPerformanceCounter(&start_time_2);

    insertion_sort(top);
    QueryPerformanceCounter(&end_time_2);
    elapsed_ms = (double)(end_time_2.QuadPart - start_time_2.QuadPart)/ frequency_2.QuadPart;
    printf("Время выполнения: %.9f секунд\n", elapsed_ms);

}
