#include <stdio.h>
#include <stdlib.h>
#include "week2_stack.h"

int main() {
    stack_t stackA;

    if (init(&stackA, 100) == STACK_FAIL) {
        printf("initial stack error\n");
        exit(1);
    }

    printf("test init function\n");
    printf("stackA.size = %d\n", stackA.size);
    printf("stackA.sp = %d\n", stackA.sp);
    printf("stackA.elements[10] = %d\n", stackA.elements[10]);

    printf("True = %d\n", TRUE);
    printf("False = %d\n", FALSE);

    // push
    for (int i = 100; i < 110; i += 2) {
        if (push(&stackA, i) != STACK_OK) {
            printf("push error %d\n", i);
        }
        else {
            printf("push %d into stack\n", i);
        }
        
    }
    printf("100 in stack = %d, 200 in stack = %d\n", is_exist(&stackA, 100), is_exist(&stackA, 200));

    // pop
    while(!is_empty(&stackA)) {
        int x;

        if (pop(&stackA, &x) != STACK_OK) {
            printf("pop error\n");
        }
        else {
            printf("pop %d from stack\n", x);
        }
    }

    delete(&stackA);
    return 0;
}