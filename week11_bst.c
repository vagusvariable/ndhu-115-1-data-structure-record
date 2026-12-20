#include "stdlib.h"
#include "week11_bst.h"

static Bst_t * create_node(int key) {
    Bst_t * node = malloc(sizeof(*node));

    if (node == NULL) {
        return NULL;
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Bst_t * insert(Bst_t * root, int key) {
    if (root == NULL) {
        return create_node(key);
    }
    if (root->key == key) {
        return root;
    }
    if (root->key < key) {
        root->right = insert(root->right, key);
    }
    else {
        root->left = insert(root->left, key);
    }
    return root;
}

Bst_t * search(Bst_t * root, int key) {
    if (root == NULL) {
        return NULL;
    }
    if (root->key == key) {
        return root;
    }
    if (root->key < key) {
        return search(root->right, key);
    }
    else {
        return search(root->left, key);
    }
}

// 找到
// 刪掉
// 接回去
Bst_t * delete_node(Bst_t * root, int key) {
    // base case, not found
    if (root == NULL) {
        return root;
    }
    // if key to be searched is in a subtree
    if (root->key > key) {
        root->left = delete_node(root->left, key);
    }
    else if (root->key < key) {
        root->right = delete_node(root->right, key);
    }
    else {
        // root->key == key
        // 1. root has no children
        // 2. root has only right child
        // 3. root has only left child
        // 4. root has both left and right children

        // 1. || 2.
        if (root->left == NULL) {
            Bst_t * temp = root->right;
            
            free(root);
            return temp;
        }
        // 3.
        if (root->right == NULL) {
            Bst_t * temp = root->left;
            
            free(root);
            return temp;
        }
        // 4.
        // max of left or
        // min of right 
        Bst_t * succ = leftmost(root->right);
        
        root->key = succ->key;
        root->right = delete_node(root->right, succ->key);
    }
    return root;
}

// min
Bst_t * leftmost(Bst_t * root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

// max
Bst_t * rightmost(Bst_t * root) {
    while (root->right != NULL) {
        root = root->right;
    }
    return root;
}

Bst_t * get_pred(Bst_t * root, int target) {
    Bst_t * target_node = search(root, target);

    if (target_node == NULL) {
        return NULL;
    }
    Bst_t * pred = leftmost(target_node);

    return pred;
}

Bst_t * get_succ(Bst_t * root, int target) {
    Bst_t * target_node = search(root, target);

    if (target_node == NULL) {
        return NULL;
    }
    Bst_t * succ = rightmost(target_node);

    return succ;
}
