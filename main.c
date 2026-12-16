#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "sort.h"
#include "other_func.h"
#include <string.h>
#include <windows.h>



int main(int argc, char *argv[]) {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            if (i + 1 < argc) {
                print_from_file();
                return 0;
            } else {
                fprintf(stderr, "Ошибка: после --file не указано имя файла!\n");
                return 1;
            }
        }
    }
    int b = 1, int_choice;
    FILE * fp = fopen("data.txt", "w");
    if (fp != NULL) fclose(fp);
    double choice;
    while(b) {
        printf("1) Ввести собственную строку для сортировки\n");
        printf("2) Протестировать на заготовленных шаблонах\n");
        printf("0) Выйти\n");
        if (scanf("%lf",&choice) != 1) {
            scanf("%*[^\n]");
            fprintf(stderr, "Неправильный ввод, попробуйте снова\n\n");
            continue;
        }
        else {
            int_choice = check_correct(choice);
            switch(int_choice) {
                case 1:
                    printf("Введите числа, которые нужно отсортировать: ");
                    my_stack* top_1 = NULL, *top_2 = NULL, *top_3 = NULL;
                    read_input(&top_1, &top_2, &top_3);
                    if (top_1 == NULL) {
                        fprintf(stderr, "Вы ввели пустой массив, попробуйте снова\n\n");
                        continue;
                    }
                    check_time(top_1, top_2,top_3,0);
                    break;
                case 2:
                    run_all_tests();
                    system("py plot_results.py");
                    break;
                case 0:
                    stack_clear_pool();
                    printf("Пока-пока");
                    b = 0;
                    break;

                default:
                    fprintf(stderr, "Неправильный ввод, попробуйте снова\n\n");
                    break;
            }
        }
    }
    return 0;
}
