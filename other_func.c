#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "sort.h"
#include "other_func.h"
#include <string.h>
#include <windows.h>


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

void check_time(my_stack* top_1, my_stack* top_2, my_stack* top_3, int n) {
    LARGE_INTEGER start_time_1, end_time_1, frequency_1, start_time_2, end_time_2, frequency_2;
    double elapsed_ms;

    FILE * fp = fopen("data.txt", "a");
    if (fp == NULL) {
        fprintf(stderr, "Ошибка открытия файла!\n");
        return;
    }
    FILE * fp_2 = fopen("data_2.txt", "w");
    if (fp_2 == NULL) {
        fprintf(stderr, "Ошибка открытия файла!\n");
        fclose(fp);
        return;
    }
    FILE * fp_3 = fopen("result.txt", "a");
    if (fp_3 == NULL) {
        fprintf(stderr, "Ошибка открытия файла!\n");
        fclose(fp);
        fclose(fp_2);
        return;
    }

    if (n != 2) {
        QueryPerformanceFrequency(&frequency_1);
        QueryPerformanceCounter(&start_time_1);

        insertion_sort(&top_1);

        QueryPerformanceCounter(&end_time_1);
        elapsed_ms = (double)(end_time_1.QuadPart - start_time_1.QuadPart) / frequency_1.QuadPart;
        printf("Время выполнения: %.7f секунд\n", elapsed_ms);
        if (n == 1) {
            fprintf(fp_3, "%.7f ", elapsed_ms);
        }

        QueryPerformanceFrequency(&frequency_2);
        QueryPerformanceCounter(&start_time_2);

        top_2 = merge_sort(top_2);
        QueryPerformanceCounter(&end_time_2);
        elapsed_ms = (double)(end_time_2.QuadPart - start_time_2.QuadPart) / frequency_2.QuadPart;
        printf("Время выполнения: %.7f секунд\n", elapsed_ms);
        if (n == 1) {
            fprintf(fp_3, "%.7f\n", elapsed_ms);
        }

        stack_reverse(&top_1);
        stack_reverse(&top_2);
        stack_reverse(&top_3);

        fprintf(fp, "Input data:\n");
        while (!stack_is_empty(top_3)) {
            fprintf(fp, "%d ", stack_top(top_3));
            fprintf(fp_2, "%d ", stack_top(top_3));
            top_3 = stack_pop(top_3);
        }
        fprintf(fp, "\n\n");
        fprintf(fp_2, "\n");

        fprintf(fp, "Insertion sort:\n");
        while (!stack_is_empty(top_1)) {
            fprintf(fp, "%d ", stack_top(top_1));
            fprintf(fp_2, "%d ", stack_top(top_1));
            top_1 = stack_pop(top_1);
        }
        fprintf(fp, "\n");
        fprintf(fp_2, "\n");

        fprintf(fp, "\nMerge sort:\n");
        while (!stack_is_empty(top_2)) {
            fprintf(fp, "%d ", stack_top(top_2));
            top_2 = stack_pop(top_2);
        }
    }
    else {
        double sum_1 = 0.0, sum_2 = 0.0;

        for (int k = 0; k < 5; k++) {
            // Восстанавливаем исходные стеки из top_3 перед каждым замером (кроме первого)
            if (k > 0) {
                while (!stack_is_empty(top_1)) top_1 = stack_pop(top_1);
                while (!stack_is_empty(top_2)) top_2 = stack_pop(top_2);

                my_stack* temp = NULL;
                while (!stack_is_empty(top_3)) {
                    int val = stack_top(top_3);
                    temp = stack_push(temp, val);
                    top_3 = stack_pop(top_3);
                }
                while (!stack_is_empty(temp)) {
                    int val = stack_top(temp);
                    top_1 = stack_push(top_1, val);
                    top_2 = stack_push(top_2, val);
                    top_3 = stack_push(top_3, val);
                    temp = stack_pop(temp);
                }
            }

            QueryPerformanceFrequency(&frequency_1);
            QueryPerformanceCounter(&start_time_1);

            insertion_sort(&top_1);

            QueryPerformanceCounter(&end_time_1);
            sum_1 += (double)(end_time_1.QuadPart - start_time_1.QuadPart) / frequency_1.QuadPart;

            QueryPerformanceFrequency(&frequency_2);
            QueryPerformanceCounter(&start_time_2);

            top_2 = merge_sort(top_2);
            QueryPerformanceCounter(&end_time_2);
            sum_2 += (double)(end_time_2.QuadPart - start_time_2.QuadPart) / frequency_2.QuadPart;
        }

        elapsed_ms = sum_1 / 5.0;
        printf("Время выполнения (среднее за 5): %.7f секунд\n", elapsed_ms);
        fprintf(fp_3, "%.7f ", elapsed_ms);

        elapsed_ms = sum_2 / 5.0;
        printf("Время выполнения (среднее за 5): %.7f секунд\n", elapsed_ms);
        fprintf(fp_3, "%.7f\n", elapsed_ms);

        stack_reverse(&top_1);
        stack_reverse(&top_2);
        stack_reverse(&top_3);

        fprintf(fp, "Input data:\n");
        while (!stack_is_empty(top_3)) {
            fprintf(fp, "%d ", stack_top(top_3));
            fprintf(fp_2, "%d ", stack_top(top_3));
            top_3 = stack_pop(top_3);
        }
        fprintf(fp, "\n\n");
        fprintf(fp_2, "\n");

        fprintf(fp, "Insertion sort:\n");
        while (!stack_is_empty(top_1)) {
            fprintf(fp, "%d ", stack_top(top_1));
            fprintf(fp_2, "%d ", stack_top(top_1));
            top_1 = stack_pop(top_1);
        }
        fprintf(fp, "\n");
        fprintf(fp_2, "\n");

        fprintf(fp, "\nMerge sort:\n");
        while (!stack_is_empty(top_2)) {
            fprintf(fp, "%d ", stack_top(top_2));
            top_2 = stack_pop(top_2);
        }
    }

    fprintf(fp, "\n\n");
    fclose(fp);
    fclose(fp_2);
    fclose(fp_3);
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
    return 0;
}

void run_all_tests(void) {
    FILE * fp_3 = fopen("result.txt", "w");
    if (fp_3 == NULL) {
        fprintf(stderr,"Ошибка открытия файла!\n");
        return;
    }
    fclose(fp_3);
    const char *test_files[13] = {
        "test_1_7.txt",
        "test_2_8.txt",
        "test_3_9.txt",
        "test_4_100.txt",
        "test_5_500.txt",
        "test_6_1000.txt",
        "test_7_2500.txt",
        "test_8_5000.txt",
        "test_9_10000.txt",
        "test_10_15000.txt",
        "test_11_20000.txt",
        "test_12_30000.txt",
        "test_13_40000.txt"
    };
    int size[13] = {7,8,9,100,500,1000,2500,5000,10000,15000,20000,30000,40000};

    for (int i = 0; i < 13; i++) {
        int size_mid;
        FILE *fp = fopen(test_files[i], "r");
        if (fp == NULL) {
            fprintf(stderr, "Не удалось открыть файл: %s\n", test_files[i]);
            continue;
        }

        printf("=== Тест %d (%s) ===\n", i + 1, test_files[i]);
        my_stack *top_1 = NULL, *top_2 = NULL, *top_3 = NULL;
        read_input_file(fp, &top_1, &top_2, &top_3);
        fclose(fp);

        if (top_1 != NULL) {
            if (size[i] > 5000) {
                check_time(top_1, top_2, top_3,1);
            }
            else {
                check_time(top_1, top_2, top_3,2);
            }
        }
        printf("\n");
    }

    printf("Тестирование завершено! Все результаты сохранены в data.txt\n");
}


void read_input_file(FILE *stream, my_stack** top_1, my_stack** top_2, my_stack** top_3) {
    char a[12] = {0};
    int b;
    int c, i = 0;

    while (1) {
        c = fgetc(stream);
        if (c == '\n' || c == EOF) break;

        if ((c >= '0' && c <= '9') || c == '-') {
            do {
                if (i < 11) {
                    a[i++] = (char)c;
                    c = fgetc(stream);
                } else {
                    fprintf(stderr, "вы ввели слишком большое число\n");
                    while (c != '\n' && c != EOF) c = fgetc(stream);
                    return;
                }
            } while (c >= '0' && c <= '9');

            a[i] = '\0';
            b = atoi(a);
            i = 0;

            *top_1 = stack_push(*top_1, b);
            *top_2 = stack_push(*top_2, b);
            *top_3 = stack_push(*top_3, b);
        }

        if (c == '\n' || c == EOF) break;
    }
}

