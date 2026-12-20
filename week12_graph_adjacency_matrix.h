#ifndef __GRAPH_ADJA_MATRIX_H__
#define __GRAPH_ADJA_MATRIX_H__

typedef struct graph {
    unsigned int size;
    int **mat;
} graph_t;

void init_graph(graph_t * gptr, int size);
void free_graph(graph_t * gptr);
int add_node(graph_t *gptr);
int delete_node(graph_t * gptr, int vertex);
int add_edge(graph_t * gptr, int i, int j, int weight);
int delete_edge(graph_t * gptr, int i, int j);
void display_matrix(graph_t * gptr);

#endif