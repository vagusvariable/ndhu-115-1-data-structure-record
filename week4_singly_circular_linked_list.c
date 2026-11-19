#include <stdio.h>
#include <stdlib.h>
#include "week4_singly_circular_linked_list.h"

// static function to create a new node
// only use in this file
static snode_t *__new_node(int x) {
    snode_t *node = malloc(sizeof(snode_t));

    if (node != NULL) {
        node->data = x;
        node->next = NULL;
    }
    return node;
}

// insert x after prev_node (插入在某一顆prev_node後面的一顆)
void insert_after(snode_t * prev_node, int x) {
    snode_t * node = __new_node(x);

    if (!node) {
        return;
    }
    if (prev_node == NULL) {
        prev_node = node;
        node->next = prev_node;
    }
    else {
        node->next = prev_node->next;
        prev_node->next = node;
    }
}

// insert x at front of list (插入成第一顆)
void insert_at_front(snode_t ** head, int x) {
    snode_t * node = __new_node(x);

    if (!node) {
        return;
    }
    // head == NULL
    if (!*head) {
        *head = node;
        node->next = *head;
    }
    else {
        snode_t *tail_node = *head;
        while (tail_node->next != *head) {
            tail_node = tail_node->next;
        }
        node->next = *head;
        tail_node->next = node;
        *head = node;
    }
}

// insert x at tail of list (插入成最後一顆)
void insert_at_tail(snode_t ** head, int x) {
    snode_t * node = __new_node(x);
    if (!node) {
        return;
    }

    if (!*head) {
        *head = node;
        node->next = *head;
    }
    else {
        snode_t * tail_node = *head;
        while (tail_node->next != *head) {
            tail_node = tail_node->next;
        }
        node->next = tail_node->next;
        tail_node->next = node;
    }
}

// delete a node from front of list
snode_t * delete_from_front(snode_t ** head) {
    if (!head) {
        return NULL;
    }
    snode_t * front_node = *head;

    if (front_node->next == *head) {
        *head = NULL;
    }
    else {
        snode_t * tail_node = *head;
        while (tail_node->next != *head) {
            tail_node = tail_node->next;
        }
        tail_node->next = (*head)->next;
        *head = (*head)->next;
    }
    front_node->next = NULL;
    return front_node;
}

void print_list(snode_t * head) {
    snode_t * ptr_node = head;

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