#include <stdio.h>
#include <stdlib.h>
#include "stack.h"
#include "sort.h"
#include "time.h"



int main()
{
    my_stack* top = NULL;
    top = stack_push(top,123);
    printf("%d\n",stack_top(top));
    top = stack_push(top,3);
    printf("%d\n",stack_top(top));
    top = stack_push(top,2);
    printf("%d\n",stack_top(top));
    top = stack_push(top,8);
    printf("%d\n",stack_top(top));
    //top = stack_pop(top);
    //printf("%d\n",stack_top(top));
    printf("%d\n",stack_length(top));

    printf("\n\n");

    printf("%d\n",go_to(top,0,4) -> data);
    printf("%d\n",go_to(top,1,4) -> data);
    printf("%d\n",go_to(top,2,4) -> data);
    printf("%d\n",go_to(top,3,4) -> data);

    check_time(top);

    printf("%d\n",go_to(top,0,4) -> data);
    printf("%d\n",go_to(top,1,4) -> data);
    printf("%d\n",go_to(top,2,4) -> data);
    printf("%d\n",go_to(top,3,4) -> data);

    while (!stack_is_empty(top)) {
        top = stack_pop(top);
    }
    return 0;
}
