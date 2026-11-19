// root node always a null node
// every node can have a maximum of 26 children (i.e. a to z)
// each node stores only 1 alphabet
// using index, every node is stored in an alphabetical order
// searching for words is done with the help of prefixes of words
#ifndef __PREFIX_TREE_H__
#define __PREFIX_TREE_H__
#define ALPHABET_SIZE 26

typedef struct trie_node {
    struct trie_node * child[ALPHABET_SIZE];
    int is_end_of_word;
} trie_node_t;

trie_node_t * create_node();
int is_empty(trie_node_t * root);
void insert(trie_node_t * root, char * string);
int search(trie_node_t * root, char * string);
trie_node_t * delete(trie_node_t * tree, char * string);

#endif