#include <stdio.h>
#include <stdlib.h>
#include "week4_doubly_circular_linked_list.h"

// static function to create a new node
// only use in this file
static dnode_t * __new_node(int x) {
    dnode_t * node = malloc(sizeof(dnode_t));

    if (node != NULL) {
        node->data = x;
        // node->next = node;
        // node->prev = node;
        node->next = NULL;
        node->prev = NULL;
    }
    return node;
}

// insert new_node after node
static void __insert_node(dnode_t * node, dnode_t * new_node) {
    new_node->next = node->next;
    node->next->prev = new_node;
    new_node->prev = node;
    node->next = new_node;
}

// insert x after prev_node
void insert_after(dnode_t * prev_node, int x) {
    dnode_t * node = __new_node(x);

    if (!node) {
        return;
    }
    if (prev_node == NULL) {
        // 要改: 要**prev_node
        // prev_node = node;
        // node->next = prev_node;
        // node->prev = prev_node;
        return;
    }
    else {
        __insert_node(prev_node, node);
    }
}

// insert x at front
void insert_at_front(dnode_t ** head, int x) {
    dnode_t * node = __new_node(x);

    if (!node) {
        return;
    }
    if (!*head) {
        *head = node;
        node->next = node;
        node->prev = node;
    }
    else {
        __insert_node((*head)->prev, node);
        *head = node;
    }
}

// // only *
// // insert x at front
// dnode_t * insert_at_front(dnode_t *head, int x) {
//     dnode_t * node = __new_node(x);

//     if (!node) return head;
//     if (!head) {
//         head = node;
//         node->next = node;
//         node->prev = node;
//     }
//     else {
//         __insert_node(head->prev, node);
//         head = node;
//     }
//     return head;
// }

// insert x at tail
void insert_at_tail(dnode_t ** head, int x) {
    dnode_t * node = __new_node(x);

    if (!node) {
        return;
    }
    if (!*head) {
        *head = node;
        node->next = node;
        node->prev = node;
    }
    else {
        __insert_node((*head)->prev, node);
    }
}

// delete a node from front
dnode_t * delete_from_front(dnode_t ** head) {
    if (!*head) {
        return NULL;
    }
    dnode_t *front_node = *head;

    // only 1 node in list
    if (front_node->next == *head) {
        *head = NULL;
    }
    else {
        *head = (*head)->next;
        front_node->prev->next = *head;
        (*head)->prev = front_node->prev;
    }
    return front_node;
}

void print_list(const dnode_t *head) {
    dnode_t * ptr_node = head;

    if (!head) {
        printf("list is empty\n");
        return;
    }
    while (ptr_node->next != head) {
        printf("%d ", ptr_node->data);
        ptr_node = ptr_node->next;
    }
    printf("%d\n", ptr_node->data);
}

void reverse_print_list(dnode_t *head) {
    dnode_t *ptr_node = head->prev;

    if (!head) {
        printf("list is empty\n");
        return;
    }
    while (ptr_node != head) {
        printf("%d ", ptr_node->data);
        ptr_node = ptr_node->prev;
    }
    printf("%d\n", ptr_node->data);
}