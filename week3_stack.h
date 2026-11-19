#ifndef __STACK_H_1
#define __STATK_H_1

#define STACK_OK     0
#define STACK_FULL  -1
#define STACK_EMPTY -2
#define STACK_FAIL  -3
#define TRUE (0==0)
#define FALSE (1==0)

typedef struct stack {
    // **: call by address
    void ** elements;
    // sizeof elements
    unsigned int size;
    // -1: null
    int sp;
} stack_t;

// interface (operation of stack)

int init(stack_t* stack_ptr, int size);
int push(stack_t* stack_ptr, void *);

int pop(stack_t* stack_ptr, void ** return_node_address);

void * pop2(stack_t * stack_ptr, int * error_code);

int is_full(const stack_t* stack_ptr);
int is_empty(const stack_t* stack_ptr);
// return 1 if node is contained in stack, where compare_func is your compare function
// compare_func return 0 if key of element_node == key (integer, float or string)
int is_exist(const stack_t* stack_ptr, void * key, int (*compare_func)(void * element_node, void * key));

#endif