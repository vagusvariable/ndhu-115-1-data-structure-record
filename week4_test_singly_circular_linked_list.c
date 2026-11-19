#include <stdio.h>
#include <stdlib.h>
#include "week4_singly_circular_linked_list.h"

// call by address
void test_at_front(snode_t **list) {
    // test insert_at_front
    for (int i = 1; i < 10; i++) {
        insert_at_front(list, i);
    }
    print_list(*list);
}

// call by value
void test_at_tail(snode_t *list) {
    // test insert_at_front
    for (int i = 1; i < 10; i++) {
        insert_at_tail(&list, i);
    }
    print_list(list);
}

int main() {
    snode_t *list = NULL;

    test_at_front(&list);
    snode_t *ptr_node = NULL;

    while (list != NULL) {
        ptr_node = delete_from_front(&list);
        printf("%d\n", ptr_node->data);
        free(ptr_node);
    }
    test_at_tail(list);
    printf("list address %p\n", list);  // NULL
    return 0;
}