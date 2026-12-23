#ifndef __BST_H__
#define __BST_H__

// binary search tree, BST
// 不重複 key
// subtrees also bst, null also bst
// inorder 小→大

typedef struct s_bst_node {
    int key;
    struct s_bst_node * left;
    struct s_bst_node * right;
} Bst_t;

Bst_t * insert(Bst_t * root, int key);
Bst_t * search(Bst_t * root, int key);
Bst_t * delete_node(Bst_t * root, int key);
Bst_t * leftmost(Bst_t * root);
Bst_t * rightmost(Bst_t * root);
Bst_t * get_pred(Bst_t * root, int target);
Bst_t * get_succ(Bst_t * root, int target);

#endif
