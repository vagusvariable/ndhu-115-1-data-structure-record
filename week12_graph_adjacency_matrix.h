#ifndef __GRAPH_ADJA_MATRIX_H__
#define __GRAPH_ADJA_MATRIX_H__

// graph
// G = (V, E)
// undirected / directed

// graph 表示方式 1
// adjacency matrix
// 使用二維陣列表示頂點之間是否有邊，適合V少E多(dense graph)

// space complexity, 2D array: O(V^2)
// time complexity of checking if 2 vertices are connected: O(1)
// time complexity of finding all neighbors of a vertex, 1D array: O(V)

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