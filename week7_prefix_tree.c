#include <stdlib.h>
#include <string.h>
#include "week7_prefix_tree.h"

trie_node_t * create_node() {
    // trie_node_t * new_node = malloc(sizeof(trie_node_t));
    // memset(new_node, 0, sizeof(trie_node_t));
    trie_node_t * new_node = calloc(1, sizeof(trie_node_t));

    return new_node;
}

int is_empty(trie_node_t * root) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (root->child[i] != NULL) {
            return 0;
        }
    }
    return 1;
}

void insert(trie_node_t * root, char * string) {
    int index;
    trie_node_t * curr_node = root;

    for (int i = 0; i < strlen(string); i++) {
        index = string[i] - 'a';
        if (curr_node->child[index] == NULL) {
            curr_node->child[index] = create_node();
        }
        curr_node = curr_node->child[index];
    }
    curr_node->is_end_of_word = 1;
}

// search a word
int search(trie_node_t * root, char * string) {
    int index;
    trie_node_t * curr_node = root;

    for (int i = 0; i < strlen(string); i++) {
        index = string[i] - 'a';
        if (curr_node->child[index] == NULL) {
            return 0;
        }
        curr_node = curr_node->child[index];
    }
    int ret = (curr_node != NULL && curr_node->is_end_of_word) ? 1 : 0;
    
    return ret;
}

static trie_node_t * delete_helper(trie_node_t * root, char * string, int depth) {
    if (root == NULL) {
        return NULL;
    }

    if (depth == strlen(string)) {
        if (root->is_end_of_word) {
            root->is_end_of_word = 0;
        }
        if (is_empty(root)) {
            free(root);
            return NULL;
        }
        return root;
    }
    int index = string[depth] - 'a';

    root->child[index] = delete_helper(root->child[index], string, depth + 1);
    if (is_empty(root) && !root->is_end_of_word) {
        free(root);
        return NULL;
    }
    return root;
}

trie_node_t * delete(trie_node_t * tree, char * string) {
    delete_helper(tree, string, 0);
}