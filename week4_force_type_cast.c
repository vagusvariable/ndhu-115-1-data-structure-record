#include <stdio.h>
#include <stdlib.h>
#include "week4_macro_linked_list.h"

struct my_data {
    list_t list;
    int data1;
    int data2;
    int data3;
};

int main() {
    struct my_data * data_ptr = malloc(sizeof(struct my_data));
    list_t *ptr_node = (list_t*) data_ptr;

    printf("address of data_ptr is %p and sizeof *data_ptr is %ld\n", data_ptr, sizeof(*data_ptr));
    printf("address of ptr_node is %p and sizeof *ptr_node is %ld\n", ptr_node, sizeof(*ptr_node));

    return 0;
}