#include <stdio.h>
#include "week7_prefix_tree.h"

int main() {
    trie_node_t * root = create_node();

    insert(root, "hello");
    insert(root, "world");
    printf("%s\n", search(root, "hello") ? "Found" : "Not Found");
    printf("%s\n", search(root, "world") ? "Found" : "Not Found");
    printf("%s\n", search(root, "geeks") ? "Found" : "Not Found");

    delete(root, "hello");
    printf("%s\n", search(root, "hello") ? "Found" : "Not Found");
    printf("%s\n", search(root, "world") ? "Found" : "Not Found");
    return 0;
}