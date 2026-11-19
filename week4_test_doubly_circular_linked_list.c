#include <stdio.h>
#include "week4_doubly_circular_linked_list.h"

void test_at_front(dnode_t * list) {
    // test insert_at_front
    for (int i = 1; i < 10; i++) {
        insert_at_front(&list, i);
    }
    print_list(list);
    reverse_print_list(list);
}

void test_at_tail(dnode_t *list) {
    // test insert_at_front
    for (int i = 1; i < 10; i++) {
        insert_at_tail(&list, i);
    }
    print_list(list);
    reverse_print_list(list);
}

int main() {
    dnode_t * list = NULL;
    test_at_front(list);
    test_at_tail(list);
    return 0;
}
