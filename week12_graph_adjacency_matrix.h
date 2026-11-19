#ifndef __GRAPH_ADJA_MATRIX_H__
#define __GRAPH_ADJA_MATRIX_H__

typedef struct graph {
    unsigned int size;
    int **mat;
} graph_t;

void init_graph(graph_t * gptr, int size);
void free_graph(graph_t * gptr);
void add_edge(graph_t * gptr, int i, int j, int weight);
void display_matrix(graph_t * gptr);

#endif