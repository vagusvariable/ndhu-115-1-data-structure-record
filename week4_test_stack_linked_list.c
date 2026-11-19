#include <stdio.h>
#include <stdlib.h>
#include "week4_stack_linked_list.h"

typedef struct my_data_node {
    list_t node;
    char name[10];
    int age;
} my_node_t;

int main() {
    my_node_t head;

    init((list_t*) &head);
    // push
    for (int i = 1; i < 5; i++) {
        my_node_t * node = malloc(sizeof(my_node_t));

        sprintf(node->name, "robert_%d", i);
        node->age = 15 + i;
        push((list_t*) &head, (list_t*) node);
        printf("push %d into stack\n", i);
    }
    // pop
    while (!is_empty((list_t*) &head)) {
        int error_code;
        my_node_t * x = (my_node_t*) pop((list_t*) &head, &error_code);

        if (error_code != STACK_OK) {
            printf("pop error\n");
        }
        else {
            printf("pop %s from stack\n", x->name);
            free(x);
        }
    }
    return 0;
}