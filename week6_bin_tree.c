#include <stdio.h>
#include <stdlib.h>
#include "week6_bin_tree.h"
#include "week3_queue_lib.h"

bt_node_t * create_node(int data) {
    bt_node_t * new_node = malloc(sizeof(bt_node_t));

    if (new_node) {
        new_node->data = data;
        new_node->left = NULL;
        new_node->right = NULL;
    }
    return new_node;
}

// self, left, right
void pre_order(bt_node_t * tree) {
    if (tree != NULL) {
        printf("%d ", tree->data);
        pre_order(tree->left);
        pre_order(tree->right);
    }
}

// left, self, right
void in_order(bt_node_t * tree) {
    if (tree) {
        in_order(tree->left);
        printf("%d ", tree->data);
        in_order(tree->right);
    }
}

// left, right, self
void post_order(bt_node_t * tree) {
    if (tree) {
        post_order(tree->left);
        post_order(tree->right);
        printf("%d ", tree->data);
    }
}

// level from left to right, then next level
void level_order(bt_node_t * tree) {
    queue_t queueB;

    if (tree == NULL) {
        return;
    }
    if (init(&queueB, 100) == QUEUE_FAIL) {
        printf("initial queue error\n");
        return;
    }
    enqueue(&queueB, (void*)tree);
    while (!is_empty(&queueB)) {
        int error_code;
        bt_node_t * node = dequeue(&queueB, &error_code);

        if (node != NULL) {
            printf("%d ", node->data);
            enqueue(&queueB, (void*) node->left);
            enqueue(&queueB, (void*) node->right);
        }
    }
    free(queueB.elements);
}

bt_node_t * search(bt_node_t * tree, int key) {
    bt_node_t * return_node = NULL;

    if (tree != NULL) {
        if (tree->data == key) {
            return_node = tree;
        }
        else if (search(tree->left, key) != NULL) {
            return_node = tree->left;
        }
        else if (search(tree->right, key) != NULL) {
            return_node = tree->right;
        }
        else {
            return_node = NULL;
        }
    }
    return return_node;
}

void insert(bt_node_t * tree, int key) {
    queue_t queueB;
    bt_node_t * parent = NULL;

    if (tree == NULL) {
        return;
    }
    if (init(&queueB, 100) == QUEUE_FAIL) {
        printf("initial queue error\n");
        return;
    }

    enqueue(&queueB, (void *) tree);
    while (!is_empty(&queueB)) {
        int error_code;
        bt_node_t * node = dequeue(&queueB, &error_code);

        if (node != NULL) {
            // check left or right child is NULL
            if (node->left == NULL) {
                parent = node;
                break;
            }
            else if (node->right == NULL) {
                parent = node;
                break;
            }
            else {
                parent = NULL;
                enqueue(&queueB, (void *) node->left);
                enqueue(&queueB, (void *) node->right);
            }
        }
    }
    free(queueB.elements);
    if (parent != NULL) {
        bt_node_t * new_node = malloc(sizeof(bt_node_t));
        
        new_node->data = key;
        new_node->left = NULL;
        new_node->right = NULL;
        if (parent->left == NULL) {
            parent->left = new_node;
        }
        else {
            parent->right = new_node;
        }
    }
}

static void delete_deepest(bt_node_t * tree, bt_node_t * d_node) {
    queue_t queueB;
    bt_node_t * curr_node;

    init(&queueB, 100);
    enqueue(&queueB, tree);
    while(!is_empty(&queueB)) {
        int error_code;

        curr_node = (bt_node_t *) dequeue(&queueB, &error_code);
        if (curr_node == d_node) {
            free(d_node);
            break;
        }
        if (curr_node->left) {
            if (curr_node->left == d_node) {
                curr_node->left = NULL;
                free(d_node);
                break;
            }
            enqueue(&queueB, (void *) curr_node->left);
        }
        if (curr_node->right) {
            if (curr_node->right == d_node) {
                curr_node->right = NULL;
                free(d_node);
                break;
            }
            enqueue(&queueB, (void *) curr_node->right);
        }
    }
    free(queueB.elements);
}

bt_node_t * delete(bt_node_t * tree, int key) {
    queue_t queueB;

    if (tree == NULL) {
        return NULL;
    }
    if (tree->left == NULL && tree->right == NULL) {
        if (tree->data == key) {
            free(tree);
            return NULL;
        }
        else {
            return tree;
        }
    }
    init(&queueB, 100);
    bt_node_t * key_node = NULL;
    bt_node_t * curr_node;

    enqueue(&queueB, tree);
    while (!is_empty(&queueB)) {
        int error_code;
        
        curr_node = (bt_node_t *) dequeue(&queueB, &error_code);
        if (curr_node->data == key) {
            key_node = curr_node;
        }
        if (curr_node->left != NULL) {
            enqueue(&queueB, (void *) curr_node->left);
        }
        if (curr_node->right != NULL) {
            enqueue(&queueB, (void *) curr_node->right);
        }
    }
    if (key_node != NULL) {
        // curr_node is the deepest
        // replace key_node by deepest node data
        key_node->data = curr_node->data;
        delete_deepest(tree, curr_node);
    }
    free(queueB.elements);
}

// height of NULL = -1
// height of leaf = 0
int height(bt_node_t * tree) {
    if (tree == NULL) {
        return -1;
    }
    // compute the height of left and right subtrees
    int l_height = height(tree->left);
    int r_height = height(tree->right);

    return (l_height > r_height ? l_height : r_height) + 1;
}

// 比大小?

// duplicate
bt_node_t * copy(bt_node_t * tree) {
    if (tree == NULL) {
        return NULL;
    }
    bt_node_t * copied = malloc(sizeof(*copied));

    if (copied == NULL) {
        return NULL;
    }
    copied->data = tree->data;
    copied->left = copy(tree->left);
    copied->right = copy(tree->right);
    return copied;
}