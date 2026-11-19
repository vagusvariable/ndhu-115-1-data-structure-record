#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "week2_stack.h"

int main() {
    stack_t stackA;
    char * postfix_expression = "984*+93/-";

    if (init(&stackA, 100) == STACK_FAIL) {
        printf("initial stack error\n");
        exit(1);
    }
    int x, y;

    for (int i = 0; i < strlen(postfix_expression); i++) {
        switch(postfix_expression[i]) {
            case '+':
                pop(&stackA, &y);
                pop(&stackA, &x);
                push(&stackA, x + y);
                break;
            case '-':
                pop(&stackA, &y);
                pop(&stackA, &x);
                push(&stackA, x - y);
                break;
            case '*':
                pop(&stackA, &y);
                pop(&stackA, &x);
                push(&stackA, x * y);
                break;
            case '/':
                pop(&stackA, &y);
                pop(&stackA, &x);
                push(&stackA, x / y);
                break;
            default:
                push(&stackA, postfix_expression[i] - '0');
        }
    }
    pop(&stackA, &x);
    printf("reuslt = %d\n", x);
    delete(&stackA);
    return 0;
}