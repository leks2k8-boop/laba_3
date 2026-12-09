#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "other_func.h"
#include <windows.h>
#include "sort.h"


void read_input(my_stack** top_1, my_stack** top_2, my_stack** top_3) {
    char a[11]; int b;
    int c, i = 0;
    for (int r = 0;;) {
        c = fgetc(stdin);
        if (c == '\n' || c == EOF) break;
        if (c == '1' || c == '2' || c == '3' || c == '4' || c == '5' || c == '6' || c == '7' || c == '8' || c == '9' || c == '0' || c == '-') {
            do {
                if (i < 11) {
                    a[i] = c;
                    i++;
                    c = fgetc(stdin);
                }
                else {
                    c = '\n';
                    printf("вы ввели слишком большое число");

                }
            }
            while (c == '1' || c == '2' || c == '3' || c == '4' || c == '5' || c == '6' || c == '7' || c == '8' || c == '9' || c == '0');
            b = atoi(a);
            for (int i = 0; i < 11; i++) {
                a[i] = '\0';
            }
            i = 0;
            *top_1 = stack_push(*top_1,b);
            *top_2 = stack_push(*top_2,b);
            *top_3 = stack_push(*top_3,b);
        }
        if (c == '\n' || c == EOF) break;
        else {
            continue;
        }
    }
}

void check_time(my_stack* top_1, my_stack* top_2, my_stack* top_3) {
        LARGE_INTEGER start_time_1, end_time_1, frequency_1, start_time_2, end_time_2, frequency_2;
        double elapsed_ms;
        FILE * fp = fopen("data.txt", "a");
        if (fp == NULL) {
            fprintf(stderr,"Ошибка открытия файла!\n");
            return;
        }
        FILE * fp_2 = fopen("data_2.txt", "w");
        if (fp_2 == NULL) {
            fprintf(stderr,"Ошибка открытия файла!\n");
            return;
        }

        QueryPerformanceFrequency(&frequency_1);
        QueryPerformanceCounter(&start_time_1);

        insertion_sort(top_1);
        QueryPerformanceCounter(&end_time_1);
        elapsed_ms = (double)(end_time_1.QuadPart - start_time_1.QuadPart)/ frequency_1.QuadPart;
        printf("Время выполнения: %.7f секунд\n", elapsed_ms);

        QueryPerformanceFrequency(&frequency_2);
        QueryPerformanceCounter(&start_time_2);

        top_2 = merge_sort(top_2);
        QueryPerformanceCounter(&end_time_2);
        elapsed_ms = (double)(end_time_2.QuadPart - start_time_2.QuadPart)/ frequency_2.QuadPart;
        printf("Время выполнения: %.7f секунд\n", elapsed_ms);

        stack_reverse(top_1);
        stack_reverse(top_2);
        stack_reverse(top_3);

        fprintf(fp, "Input data:\n");
        while (!stack_is_empty(top_3)) {
            fprintf(fp, "%d ", stack_top(top_3));
            fprintf(fp_2, "%d ", stack_top(top_3));
            top_3 = stack_pop(top_3);
        }
        fprintf(fp,"\n\n");
        fprintf(fp_2,"\n");

        fprintf(fp, "Insertion sort:\n");
        while (!stack_is_empty(top_1)) {
            fprintf(fp, "%d ", stack_top(top_1));
            fprintf(fp_2, "%d ", stack_top(top_1));
            top_1 = stack_pop(top_1);
        }
        fprintf(fp,"\n");
        fprintf(fp_2,"\n");

        fprintf(fp, "\nMerge sort:\n");
        while (!stack_is_empty(top_2)) {
            fprintf(fp, "%d ", stack_top(top_2));
            top_2 = stack_pop(top_2);
        }
    fprintf(fp,"\n\n");

    fclose(fp);
    fclose(fp_2);
}

void print_from_file() {
    FILE *fp = fopen("data_2.txt", "r");
    if (fp == NULL) {
        fprintf(stderr,"Ошибка открытия файла!\n");
        return;
    }

    char line[100000];
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    fclose(fp);
}

int check_correct(double n) {
    if (check_scanf() == -1) return -1;
    if (n - (int)n != 0) {
        return -1;
    }
    else {
        if (n < 0) {
            return -1;
        }
        else {
            return (int)n;
        }
    }
}

int check_scanf(void) {
    char ch;
    scanf("%c",&ch);
    if (ch != '\n') {
        scanf("%*[^\n]");
        return -1;
    }
}
