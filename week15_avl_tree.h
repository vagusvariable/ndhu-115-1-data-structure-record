#ifndef __AVL_TREE_H__
#define __AVL_TREE_H__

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
