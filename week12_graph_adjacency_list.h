#ifndef __GRAPH_ADJA_LIST_H__
#define __GRAPH_ADJA_LIST_H__

#include <stdlib.h>
#include <stdbool.h>

// graph
// G = (V, E)
// undirected / directed

// graph 表示方式 2
// adjacency list
// 每個 vertex 都有一份 linked list，記錄它的鄰居，適合E少的sparse graph

// space complexity: O(V+E)
// time complexity of checking if 2 vertices are connected: worst O(deg(v))
// time complexity of finding all neighbors of a vertex: O({deg}(v))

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