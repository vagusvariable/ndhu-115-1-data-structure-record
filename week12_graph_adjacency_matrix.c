#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "week12_graph_adjacency_matrix.h"

void init_graph(graph_t * gptr, int size) {
    gptr->size = size;
    gptr->mat = malloc(sizeof(int*) * size);
    if (gptr->mat == NULL) {
        return;
    }
    for (int i = 0; i < size; i++) {
        gptr->mat[i] = malloc(sizeof(int) * size);
        if (gptr->mat[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(gptr->mat[j]);
            }
            free(gptr->mat);
            return;
        }
        memset(gptr->mat[i], 0, sizeof(int) * size);
    }
}

void free_graph(graph_t * gptr) {
    for (int i = 0; i < gptr->size; i++) {
        free(gptr->mat[i]);
    }
    free(gptr->mat);
    gptr->size = 0;
}

void add_edge(graph_t * gptr, int i, int j, int weight) {
    if (i >= gptr->size || j >= gptr->size) {
        return;
    }
    gptr->mat[i][j] = weight;
}

void display_matrix(graph_t * gptr) {
    for (int i = 0; i < gptr->size; i++) {
        for (int j = 0; j < gptr->size; j++) {
            printf("%d ", gptr->mat[i][j]);
        }
        printf("\n");
    }
}