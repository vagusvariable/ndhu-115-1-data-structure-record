#ifndef __STACK_LIST_H__
#define __STACK_LIST_H__
#include "week4_macro_linked_list.h"

#define STACK_OK     0
// #define STACK_FULL  -1
// #define STACK_EMPTY -2
#define STACK_FAIL  -3
// #define TRUE (0==0)
// #define FALSE (1==0)

// interface (operation of stack)

int init(list_t *);
int push(list_t *, list_t *);
list_t * pop(list_t *, int * error_code);
// linked list full...
// int is_full(list_t * stack);
int is_empty(list_t * stack);
// return 1 if node is contained in stack
// compare_func is your compare function, compare_func return 0 if key of element_node == key (some types)
int is_exist(list_t * stack, void * key, int (*compare_func)(void * element_node, void *key));

#endif