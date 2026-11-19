#include <stdio.h>
#include "week6_bin_tree.h"
#include "week3_queue_lib.h"

int main() {
    // initialize and allocate memory for tree nodes
    bt_node_t * first_node = create_node(2);
    bt_node_t * second_node = create_node(3);
    bt_node_t * third_node = create_node(4);
    bt_node_t * fourth_node = create_node(5);

    // connect binary tree nodes
    first_node->left = second_node;
    first_node->right = third_node;
    second_node->left = fourth_node;

    pre_order(first_node);
    printf("\n");
    in_order(first_node);
    printf("\n");
    post_order(first_node);
    printf("\n");
    level_order(first_node);
    printf("\n");

    bt_node_t * find_node = search(first_node, 13);
    printf("%p\n", find_node);

    insert(first_node, 6);
    pre_order(first_node);
    printf("\n");
    in_order(first_node);
    printf("\n");
    level_order(first_node);
    printf("\n");

    delete(first_node, 2);
    printf("delete 2\n");
    pre_order(first_node);
    printf("\n");
    in_order(first_node);
    printf("\n");
    return 0;
}