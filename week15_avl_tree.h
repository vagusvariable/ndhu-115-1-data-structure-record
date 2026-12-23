#ifndef __AVL_TREE_H__
#define __AVL_TREE_H__

// AVL tree
// self-balanced BST
// tree height log n
// |height(left)-height(right)| ≤ 1
// BF = balance factor = height(left) - height(right)

// LL: right rotation
// RR: left rotation
// LR: left rotation + right rotation
// RL: right rotation + left rotation

// search: O(log n)
// insert: O(log n)
// delete: O(log n)
// find min: O(log n)
// find max: O(log n)
// traversal: O(n)

typedef struct avl_node {
    int key;
    int height;
    struct avl_node * left;
    struct avl_node * right;
} avl_node_t;

avl_node_t * avl_insert(avl_node_t * root, int key);
avl_node_t * avl_search(avl_node_t * root, int key);
avl_node_t * avl_delete(avl_node_t * root, int key);
void inorder(avl_node_t * root);
void free_avl_tree(avl_node_t * root);

#endif
