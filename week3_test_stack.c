#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "week3_stack.h"

typedef struct my_data_node {
    char name[10];
    int age;
} my_node_t;

int compare_name(void * node, void * key) {
    my_node_t * my_node = (my_node_t *)node;

    return strcmp(my_node->name, key);
}

int compare_age(void * node, void * key) {
    my_node_t * my_node = (my_node_t *)node;
    int *age = (int*) key;

    if (my_node->age == *age) {
        return 0;
    }
    return 1;
}

int main() {
    stack_t stackA;

    if (init(&stackA, 100) == STACK_FAIL) {
        printf("initial stack error\n");
        exit(1);
    }

    // push
    for (int i = 1; i < 5; i++) {
        my_node_t * node = (my_node_t *)malloc(sizeof(my_node_t));
        sprintf(node->name, "robert_%d", i);
        node->age = 15 + i;
        if (push(&stackA, (void*)node) != STACK_OK) {
            printf("push error %d\n", i);
        }
        printf("push %d into stack\n", i);
    }

    printf("robert_1 in stack = %d, robert_100 in stack %d\n", is_exist(&stackA, (void*) "robert_1", compare_name), is_exist(&stackA, (void*) "robert_100", compare_name));
    int age1 = 16, age2 = 100;

    printf("age 16 in stack = %d, age 100 in stack = %d\n", is_exist(&stackA, (void*) & age1, compare_age), is_exist(&stackA, (void*) & age2, compare_age));

    // pop
    while (!is_empty(&stackA)) {
        my_node_t * x;
        
        if (pop(&stackA, (void**) &x) != STACK_OK) {
            printf("pop error\n");
        }
        else {
            printf("pop %s from stack\n", x->name);
            free(x);
        }
    }

    // // pop2
    // while (!is_empty(&stackA)) {
    //     int error_code;
    //     my_node_t *x = pop2(&stackA, &error_code);

    //     if (error_code != STACK_OK) {
    //         printf("pop error\n");
    //     }
    //     else {
    //         printf("pop %s from stack\n", x->name);
    //         free(x);
    //     }
    // }

    return 0;
}