#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "sort.h"
#include "other_func.h"
#include <string.h>
#include <windows.h>



int main(int argc, char *argv[]) {

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0) {
            if (i + 1 < argc) {
                print_from_file();
                return 0;
            } else {
                fprintf(stderr, "Îøèáêà: ïîñëå --file íå óêàçàíî èìÿ ôàéëà!\n");
                return 1;
            }
        }
    }
    int b = 1, int_choice;
    FILE * fp = fopen("data.txt", "w");
    if (fp != NULL) fclose(fp);
    double choice;
    while(b) {
        printf("1) Ââåñòè ñîáñòâåííóþ ñòðîêó äëÿ ñîðòèðîâêè\n");
        printf("2) Ïðîòåñòèðîâàòü íà çàãîòîâëåííûõ øàáëîíàõ\n");
        printf("0) Âûéòè\n");
        if (scanf("%lf",&choice) != 1) {
            scanf("%*[^\n]");
            fprintf(stderr, "Íåïðàâèëüíûé ââîä, ïîïðîáóéòå ñíîâà\n\n");
            continue;
        }
        else {
            int_choice = check_correct(choice);
            switch(int_choice) {
                case 1:
                    printf("Ââåäèòå ÷èñëà, êîòîðûå íóæíî îòñîðòèðîâàòü: ");
                    my_stack* top_1 = NULL, *top_2 = NULL, *top_3 = NULL;
                    read_input(&top_1, &top_2, &top_3);
                    if (top_1 == NULL) {
                        fprintf(stderr, "Âû ââåëè ïóñòîé ìàññèâ, ïîïðîáóéòå ñíîâà\n\n");
                        continue;
                    }
                    check_time(top_1, top_2,top_3,0);
                    break;
                case 2:
                    run_all_tests();
                    system("py plot_results.py");
                    break;
                case 0:
                    printf("Ïîêà-ïîêà");
                    b = 0;
                    break;
                default:
                    fprintf(stderr, "Íåïðàâèëüíûé ââîä, ïîïðîáóéòå ñíîâà\n\n");
                    break;
            }
        }
    }
    return 0;
}
