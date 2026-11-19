// tree no loop
// root 根
// path
// child
// left child
// right child
// parent
// sibling
// subtree
// leaf
// height
// level, from zero
// key, value, 值
// internal node
// external node == leaf
// node n
// edge n - 1

#ifndef __BINTREE_H__
#define __BINTREE_H__

// typedef struct bt_node {
//     struct bt_node * left;
//     struct bt_node * right;
// } bt_node_t;

typedef struct bt_node {
    int data;
    struct bt_node * left;
    struct bt_node * right;
} bt_node_t;

bt_node_t * create_node(int data);
void pre_order(bt_node_t * tree);
void in_order(bt_node_t * tree);
void post_order(bt_node_t * tree);
void level_order(bt_node_t * tree);
bt_node_t * search(bt_node_t * tree, int key);
void insert(bt_node_t * tree, int key);
bt_node_t * delete(bt_node_t * tree, int key);
int height(bt_node_t * tree);

#endif