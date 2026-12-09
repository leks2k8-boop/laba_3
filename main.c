#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "sort.h"
#include "time.h"



int main()
{
    printf("¬ведите числа, которые нужно отсортировать: ");
    FILE * fp = fopen("data.txt", "w");
    my_stack* top = NULL;
    top = stack_push(top,8);
    printf("%d\n",stack_top(top));
    top = stack_push(top,6);
    printf("%d\n",stack_top(top));
    top = stack_push(top,4);
    printf("%d\n",stack_top(top));
    top = stack_push(top,2);
    printf("%d\n",stack_top(top));

    my_stack* top_1 = NULL;
    top_1 = stack_push(top_1,7);
    printf("%d\n",stack_top(top_1));
    top_1 = stack_push(top_1,5);
    printf("%d\n",stack_top(top_1));
    top_1 = stack_push(top_1,3);
    printf("%d\n",stack_top(top_1));
    top_1 = stack_push(top_1,1);
    printf("%d\n",stack_top(top_1));

    check_time(top, top_1);
    fclose(fp);
    return 0;
}
