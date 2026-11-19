#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "week3_stack.h"

int init(stack_t* stack_ptr, int size) {
    if (size > 0) {
        stack_ptr->elements = (void**)malloc(size * sizeof(void*));
        if (stack_ptr->elements == NULL) {
            return STACK_FAIL;
        }
        memset(stack_ptr->elements, 0, size*sizeof(void*));
        stack_ptr->size = size;
        stack_ptr->sp = -1;
        return STACK_OK;
    }
    return STACK_FAIL;
}

int push(stack_t* stack_ptr, void * node) {
    if (is_full(stack_ptr)) {
        return STACK_FULL;
    }
    stack_ptr->sp++;
    stack_ptr->elements[stack_ptr->sp] = node;
    return STACK_OK;
}

int pop(stack_t* stack_ptr, void ** return_node_address) {
    if (is_empty(stack_ptr)) {
        return STACK_EMPTY;
    }
    *return_node_address = stack_ptr->elements[stack_ptr->sp];
    stack_ptr->sp--;
    return STACK_OK;
}

void * pop2(stack_t * stack_ptr, int * error_code) {
    if (is_empty(stack_ptr)) {
        *error_code = STACK_EMPTY;
        return NULL;
    }
    *error_code = STACK_OK;
    void * return_node = stack_ptr->elements[stack_ptr->sp];
    
    stack_ptr->sp--;
    return return_node;
}

int is_full(const stack_t* stack_ptr) {
    return stack_ptr->sp >= (int) (stack_ptr->size - 1);
}
int is_empty(const stack_t* stack_ptr) {
    return stack_ptr->sp < 0;
}
// return 1 if node is contained in stack, where compare_func is your compare function
// compare_func return 0 if key of element_node == key (integer, float or string)
int is_exist(const stack_t* stack_ptr, void * key, int (*compare_func)(void * element_node, void * key)) {
    for (int i = 0; i <= stack_ptr->sp; i++) {
        if (compare_func(stack_ptr->elements[i], key) == 0) {
            return 1;
        }
    }
    return 0;
}