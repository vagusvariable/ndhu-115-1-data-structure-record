#ifndef __SLIST_H__
#define __SLIST_H__

// singly node type
typedef struct snode {
    int data;
    struct snode * next;
} snode_t;

// operation of singly linked list

// // 因為只用在week4_singly_circular_linked_list.c
// snode_t *new_node(int x);

// insert x after prev_node (插入在某一顆prev_node後面的一顆)
void insert_after(snode_t * prev_node, int x);
// insert x at front of list (插入成第一顆)
void insert_at_front(snode_t ** head, int x);
// insert x at tail of list (插入成最後一顆)
void insert_at_tail(snode_t ** head, int x);
// delete a node from front of list
snode_t * delete_from_front(snode_t ** head);
void print_list(snode_t * head);

#endif