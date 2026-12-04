#include <stdio.h>
#include <stdlib.h>
#include "stack.h"



int main()
{
    my_stack* top = NULL;
    top = stack_push(top,1);
    printf("%d\n",stack_top(top));
    top = stack_push(top,2);
    printf("%d\n",stack_top(top));
    top = stack_push(top,3);
    printf("%d\n",stack_top(top));
    top = stack_push(top,4);
    printf("%d\n",stack_top(top));
    return 0;
}
