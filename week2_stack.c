// for NULL
#include <stdio.h>
// for malloc
#include <stdlib.h>
// for memset
#include <string.h>
#include "week2_stack.h"

int init(stack_t* stack_ptr, int size) {
    if (size > 0) {
        stack_ptr->elements = (int*)malloc(size * sizeof(int));
        if (stack_ptr->elements == NULL) {
            return STACK_FAIL;
        }

        // 清空, set all array elements -1
        memset(stack_ptr->elements, -1, size * sizeof(int));
        stack_ptr->sp = -1;
        stack_ptr->size = size;

        return STACK_OK;
    }
    return STACK_FAIL;
}

int push(stack_t* stack_ptr, int data) {
    if (is_full(stack_ptr)) return STACK_FULL;

    stack_ptr->sp++;
    stack_ptr->elements[stack_ptr->sp] = data;

    return STACK_OK;
}

// call by address, return_value = top of stack
int pop(stack_t* stack_ptr, int* return_value) {
    if (is_empty(stack_ptr)) return STACK_EMPTY;

    *return_value = stack_ptr->elements[stack_ptr->sp];
    stack_ptr->sp--;

    return STACK_OK;
}

// return 1 if stacl is full
int is_full(const stack_t* stack_ptr) {
    return (stack_ptr->sp >= (int) stack_ptr->size - 1);
}
// return 1 if stack is empty
int is_empty(const stack_t* stack_ptr) {
    // return (stack_ptr->sp == -1);
    return (stack_ptr->sp < 0);
}
// return 1 if x is contained in stack
int is_exist(const stack_t* stack_ptr, int x) {
    for (int i = 0; i < stack_ptr->sp; i++) {
        if (stack_ptr->elements[i] == x) {
            return 1;
        }
    }
    return 0;
}

void delete(stack_t * stack_ptr) {
    while (stack_ptr->sp != -1) {
        free(&stack_ptr->elements[stack_ptr->sp]);
        stack_ptr->sp--;
    }
}

