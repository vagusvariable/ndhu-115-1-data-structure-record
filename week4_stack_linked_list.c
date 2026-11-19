#include <stdio.h>
#include <stdlib.h>
#include "week4_stack_linked_list.h"
#include "week4_macro_linked_list.h"

int init(list_t * stack) {
    init_list(stack);
}

int push(list_t * stack, list_t * node) {
    list_add((list_t*) node, (list_t*) stack);
}

list_t * pop(list_t * stack, int * error_code) {
    error_code = is_empty(stack) ? STACK_FAIL : STACK_OK;
    if (*error_code == STACK_OK) {
        list_t * entry = stack->next;

        list_del(entry);
        return entry;
    }
    return NULL;
}

int is_empty(list_t * stack) {
    return list_is_empty(stack);
}

// return 1 if node is contained in stack
// compare_func is your compare function, compare_func return 0 if key of element_node == key (some types)
int is_exist(list_t * stack, void * key, int (*compare_func)(void * element_node, void *key)) {
    list_t * curr_node = stack->next;

    while (curr_node != stack) {
        if (!compare_func((void*) curr_node, key)) {
            return 1;
        }
        curr_node = curr_node->next;
    }
    return 0;
}
