#include <stdio.h>
#include <stdlib.h>
#include "week12_graph_adjacency_list.h"

void init_graph(graph_t * gptr, int size) {
    gptr->size = size;
    gptr->mat = malloc(sizeof(struct gnode) * size);
    if (gptr->mat == NULL) {
        gptr->size = 0;
        return;
    }
    for (int i = 0; i < size; i++) {
        gptr->mat[i].next = NULL;
        gptr->mat[i].weight = 0;
        gptr->mat[i].data = i;
    }
}

void free_graph(graph_t * gptr) {
    struct gnode * ptr, * next;

    for (int i = 0; i < gptr->size; i++) {
        ptr = gptr->mat[i].next;
        while (ptr != NULL) {
            next = ptr->next;
            free(ptr);
            ptr = next;
        }
    }
    free(gptr->mat);
    gptr->size = 0;
}

// insert at head
void add_edge(graph_t * gptr, int i, int j, int weight) {
    if (i >= gptr->size || j >= gptr->size || i < 0 || j < 0) {
        return;
    }
    struct gnode * new_node = malloc(sizeof(*new_node));

    if (new_node == NULL) {
        return;
    }
    new_node->weight = weight;
    new_node->data = j;
    new_node->next = gptr->mat[i].next;
    gptr->mat[i].next = new_node;
}

void display_list(graph_t * gptr) {
    struct gnode * ptr;
    struct gnode * next;

    for (int i = 0; i < gptr->size; i++) {
        printf("%d -> ", i);
        ptr = gptr->mat[i].next;
        while (ptr != NULL) {
            if (ptr->next == NULL) {
                printf("%d(%d)\n", ptr->data, ptr->weight);
            }
            else {
                printf("%d(%d) -> ", ptr->data, ptr->weight);
            }
            ptr = ptr->next;
        }
    }
}