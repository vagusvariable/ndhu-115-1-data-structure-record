#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "week12_graph_adjacency_matrix.h"

void init_graph(graph_t * gptr, int size) {
    gptr->size = 0;
    gptr->mat = NULL;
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
    gptr->size = size;
}

void free_graph(graph_t * gptr) {
    for (int i = 0; i < gptr->size; i++) {
        free(gptr->mat[i]);
    }
    free(gptr->mat);
    gptr->size = 0;
}

// return the index of added node
int add_node(graph_t *gptr) {
    int new_size = gptr->size + 1;
    int ** new_mat = malloc(new_size * sizeof(int*));

    if (new_mat == NULL) {
        return -1;
    }
    for (int i = 0; i < new_size; i++) {
        new_mat[i] = calloc(new_size, sizeof(int));
        if (new_mat[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(new_mat[j]);
            }
            free(new_mat);
            return -1;
        }
    }
    for (int i = 0; i < gptr->size; i++) {
        for (int j = 0; j < gptr->size; j++) {
            new_mat[i][j] = gptr->mat[i][j];
        }
    }
    for (int i = 0; i < gptr->size; i++) {
        free(gptr->mat[i]);
    }
    free(gptr->mat);
    gptr->mat = new_mat;
    gptr->size = new_size;
    return new_size - 1;
}

int delete_node(graph_t * gptr, int vertex) {
    if (vertex < 0 || vertex >= gptr->size) {
        return 0;
    }
    int new_size = gptr->size - 1;
    int ** new_mat = NULL;

    if (new_size > 0) {
        new_mat = malloc(new_size * sizeof(int*));
        if (new_mat == NULL) {
            return 0;
        }
        for (int i = 0; i < new_size; i++) {
            new_mat[i] = malloc(new_size * sizeof(int));
            if (new_mat[i] == NULL) {
                for (int j = 0; j < i; j++) {
                    free(new_mat[j]);
                }
                free(new_mat);
                return 0;
            }
        }
        int new_i = 0;

        for (int i = 0; i < gptr->size; i++) {
            if (i == vertex) {
                continue;
            }
            int new_j = 0;

            for (int j = 0; j < gptr->size; j++) {
                if (j == vertex) {
                    continue;
                }
                new_mat[new_i][new_j] = gptr->mat[i][j];
                new_j++;
            }
            new_i++;
        }
    }
    for (int i = 0; i < gptr->size; i++) {
        free(gptr->mat[i]);
    }
    free(gptr->mat);
    gptr->mat = new_mat;
    gptr->size = new_size;
    return 1;
}

int add_edge(graph_t * gptr, int i, int j, int weight) {
    if (i < 0 || i >= gptr->size || j < 0 || j >= gptr->size) {
        return 0;
    }
    gptr->mat[i][j] = weight;
    return 1;
}

int delete_edge(graph_t * gptr, int i, int j) {
    if (i < 0 || i >= gptr->size || j < 0 || j >= gptr->size) {
        return 0;
    }
    if (gptr->mat[i][j] == 0) {
        return 0;
    }
    gptr->mat[i][j] = 0;
    return 1;
}

void display_matrix(graph_t * gptr) {
    for (int i = 0; i < gptr->size; i++) {
        for (int j = 0; j < gptr->size; j++) {
            printf("%d ", gptr->mat[i][j]);
        }
        printf("\n");
    }
}