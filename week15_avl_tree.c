#include <stdio.h>
#include <stdlib.h>
#include "week15_avl_tree.h"

// NULL = 0
// leaf = 1

static int get_height(avl_node_t * node) {
    if (node == NULL) {
        return 0;
    }
    return node->height;
}

static int get_balance_factor(avl_node_t * node) {
    if (node == NULL) {
        return 0;
    }
    return get_height(node->left) - get_height(node->right);
}

static int max(int a, int b) {
    return a > b ? a : b;
}

static void update_height(avl_node_t * node) {
    node->height = 1 + max(get_height(node->left), get_height(node->right));
}

static avl_node_t * rotate_right(avl_node_t * root) {
    avl_node_t * new_root = root->left;
    avl_node_t * middle_subtree = new_root->right;

    new_root->right = root;
    root->left = middle_subtree;
    update_height(root);
    update_height(new_root);
    return new_root;
}

static avl_node_t * rotate_left(avl_node_t * root) {
    avl_node_t * new_root = root->right;
    avl_node_t * middle_subtree = new_root->left;

    new_root->left = root;
    root->right = middle_subtree;
    update_height(root);
    update_height(new_root);
    return new_root;
}

static avl_node_t * rebalance(avl_node_t * node) {
    if (node == NULL) {
        return NULL;
    }
    update_height(node);
    int balance_factor = get_balance_factor(node);

    // left-heavy
    if (balance_factor > 1) {
        // LR
        if (get_balance_factor(node->left) < 0) {
            node->left = rotate_left(node->left);
        }
        // LL
        return rotate_right(node);
    }
    // right-heavy
    if (balance_factor < -1) {
        // RL
        if (get_balance_factor(node->right) > 0) {
            node->right = rotate_right(node->right);
        }
        // RR
        return rotate_left(node);
    }
    return node;
}

avl_node_t * avl_insert(avl_node_t * root, int key) {
    // 1. find insertion position
    if (root == NULL) {
        avl_node_t * new_node = malloc(sizeof(avl_node_t));

        if (new_node == NULL) {
            return NULL;
        }
        new_node->key = key;
        new_node->height = 1;
        new_node->left = NULL;
        new_node->right = NULL;
        return new_node;
    }
    // 2. BST insertion
    if (key < root->key) {
        avl_node_t * new_left = avl_insert(root->left, key);

        if (new_left == NULL) {
            return root;
        }
        root->left = new_left;
    }
    else if (key > root->key) {
        avl_node_t * new_right = avl_insert(root->right, key);

        if (new_right == NULL) {
            return root;
        }
        root->right = new_right;
    }
    else {
        // ignore duplicate keys
        return root;
    }
    // 3. update height and rebalance
    return rebalance(root);
}

avl_node_t * avl_search(avl_node_t * root, int key) {
    if (root == NULL || root->key == key) {
        return root;
    }
    if (key < root->key) {
        return avl_search(root->left, key);
    }
    return avl_search(root->right, key);
}

static avl_node_t * find_min(avl_node_t * root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

static avl_node_t * find_max(avl_node_t * root) {
    while (root->right != NULL) {
        root = root->right;
    }
    return root;
}

avl_node_t * avl_delete(avl_node_t * root, int key) {
    if (root == NULL) {
        return NULL;
    }
    // 1. BST deletion
    if (key < root->key) {
        root->left = avl_delete(root->left, key);
    }
    else if (key > root->key) {
        root->right = avl_delete(root->right, key);
    }
    else {
        // target node found
        // case 1 & 2: 0 or 1 child
        if (root->left == NULL || root->right == NULL) {
            avl_node_t * child = (root->left != NULL) ? root->left : root->right;

            free(root);
            return child;
        }
        // case 3: 2 children
        avl_node_t * successor = find_min(root->right);

        root->key = successor->key;
        root->right = avl_delete(root->right, successor->key);
    }
    // 2. update height and rebalance
    return rebalance(root);
}

// inorder traversal
void inorder(avl_node_t * root) {
    if (root == NULL) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

// postorder
void free_avl_tree(avl_node_t * root) {
    if (root == NULL) {
        return;
    }
    free_avl_tree(root->left);
    free_avl_tree(root->right);
    free(root);
}