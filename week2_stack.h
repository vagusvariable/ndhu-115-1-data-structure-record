#ifndef __STACK_H_
#define __STACK_H_

#define STACK_OK     0
#define STACK_FULL  -1
#define STACK_EMPTY -2
#define STACK_FAIL  -3
#define TRUE (0==0)
#define FALSE (1==0)

typedef struct stack {
    int *elements;
    // sizeof elements
    unsigned int size;
    // -1: null
    int sp;
} stack_t;

// interface (operation of stack)

int init(stack_t* stack_ptr, int size);
int push(stack_t* stack_ptr, int data);
// call by address, return_value = top of stack
int pop(stack_t* stack_ptr, int* return_value);
void delete(stack_t * stack_ptr);

// return 1 if stacl is full
int is_full(const stack_t* stack_ptr);
// return 1 if stack is empty
int is_empty(const stack_t* stack_ptr);
// return 1 if x is contained in stack
int is_exist(const stack_t* stack_ptr, int x);

#endif