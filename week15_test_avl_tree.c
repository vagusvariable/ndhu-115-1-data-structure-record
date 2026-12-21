#include <stdio.h>
#include <stdlib.h>
#include "week15_avl_tree.h"

int main(void) {
    avl_node_t * root = NULL;
    int values[] = {12, 8, 18, 5, 11, 17, 4};
    int count = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < count; i++) {
        root = avl_insert(root, values[i]);
    }
    printf("Inorder: ");
    inorder(root);
    putchar('\n');
    int key = 18;
    avl_node_t * target = avl_search(root, key);

    if (target != NULL) {
        printf("Found: %d\n", target->key);
    }
    else {
        printf("%d not found\n", key);
    }
    root = avl_delete(root, key);
    printf("After deleting %d:\n", key);
    inorder(root);
    putchar('\n');
    key = 8;
    root = avl_delete(root, key);
    printf("After deleting %d:\n", key);
    inorder(root);
    putchar('\n');
    free_avl_tree(root);
    return 0;
}
