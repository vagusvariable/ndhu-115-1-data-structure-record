#ifndef __GRAPH_ADJA_LIST_H__
#define __GRAPH_ADJA_LIST_H__

#include <stdlib.h>
#include <stdbool.h>

// list: its neighbors
struct gnode {
    int data;
    int weight;
    struct gnode * next;
};

typedef struct {
    size_t size;
    struct gnode * mat;
} graph_t;

// basic operations
void init_graph(graph_t * gptr, int size);
void free_graph(graph_t * gptr);
int add_node(graph_t * gptr);
bool delete_node(graph_t * gptr, int vertex);
bool add_edge(graph_t * gptr, int i, int j, int weight);
bool delete_edge(graph_t * gptr, int i, int j);
void display_list(graph_t * gptr);
void dfs(graph_t * gptr, int vertex, bool * visited);
void bfs(graph_t * gptr, int start);

#endif