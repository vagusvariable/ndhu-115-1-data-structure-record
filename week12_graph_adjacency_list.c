#include <stdlib.h>
#include "week9_graph_adjacency_list.h"

void init_graph(graph_t * gptr, int size) {
    gptr->size = size;
    gptr->mat = malloc(sizeof(struct gnode) * size);
    if (gptr->mat == NULL) {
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
}
void add_edge(graph_t * gptr, int i, int j, int weight);
void display_list(graph_t * gptr);