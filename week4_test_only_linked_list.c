#include <stdio.h>
#include <stdlib.h>
#include "week4_only_linked_list.h"

typedef struct My_DATA {
    list_t list;
    int data1;
    int data2;
    int data3;
} my_data_t;

my_data_t * add_node_tail(list_t *head) {
    my_data_t * entry;

    entry = malloc(sizeof(my_data_t));
    // list_add_tail((list_t*)entry, head);
    list_add_tail(&entry->list, head);
    return entry;
}

my_data_t *add_node(list_t *head) {
    my_data_t * entry;

    entry = malloc(sizeof(my_data_t));
    list_add(&entry->list, head);
    return entry;
}

void remove_node(my_data_t * entry) {
    printf("\nremove: data1 = %d (list %p, next %p, prev %p)\n", entry->data1, &entry->list, entry->list.next, entry->list.prev);
    list_del(&entry->list);
    free(entry);
}

void free_list(list_t *head) {
    list_t * list_ptr = head->next;
    my_data_t * entry;

    while (list_ptr != head) {
        entry = (my_data_t*) list_ptr;
        remove_node(entry);
        list_ptr = head->next;
    }
}

void print_list(list_t *head) {
    list_t * list_ptr;
    my_data_t * entry;

    for (list_ptr = head->next; list_ptr != head; list_ptr = list_ptr->next) {
        entry = (my_data_t*) list_ptr;
        printf("entry->data1 = %d | list addr = %p | next = %p | prev = %p\n", entry->data1, &entry->list, entry->list.next, entry->list.prev);
    }
}

int main() {
    list_t * head = malloc(sizeof(list_t));

    init_list(head);
    my_data_t * item_ptr1 = add_node(head);

    item_ptr1->data1 = 100;
    my_data_t * item_ptr2 = add_node(head);

    item_ptr2->data1 = 200;
    my_data_t * item_ptr3 = add_node(head);

    item_ptr3->data1 = 300;
    my_data_t * item_ptr4 = add_node(head);

    item_ptr4->data1 = 400;
    print_list(head);
    remove_node(item_ptr3);
    print_list(head);
    free_list(head);

    item_ptr1 = add_node_tail(head);
    item_ptr1->data1 = 100;
    item_ptr2 = add_node_tail(head);
    item_ptr2->data1 = 200;
    item_ptr3 = add_node_tail(head);
    item_ptr3->data1 = 300;
    item_ptr4 = add_node_tail(head);
    item_ptr4->data1 = 400;
    print_list(head);
    free_list(head);
    return 0;
}
