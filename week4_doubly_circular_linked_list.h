#ifndef __DLIST_H__
#define __DLIST_H__

typedef struct dnode {
    int data;
    struct dnode *next;
    struct dnode *prev;
} dnode_t;

// interface

// insert x after prev_node
void insert_after(dnode_t * prev_node, int x);
// insert x at front
void insert_at_front(dnode_t ** head, int x);
// insert x at tail
void insert_at_tail(dnode_t ** head, int x);
// delete a node from front
dnode_t * delete_from_front(dnode_t ** head);
void print_list(const dnode_t *head);
void reverse_print_list(dnode_t *head);

#endif