#include <stdio.h>
#include <stdbool.h>
#include "week12_graph_adjacency_list.h"

int main() {
    graph_t graph;

    init_graph(&graph, 4);
    // directed
    add_edge(&graph, 0, 1, 1);
    add_edge(&graph, 1, 0, 1);
    
    add_edge(&graph, 0, 2, 1);
    add_edge(&graph, 2, 0, 1);
    
    add_edge(&graph, 1, 2, 1);
    add_edge(&graph, 2, 1, 1);
    
    add_edge(&graph, 2, 3, 1);
    add_edge(&graph, 3, 2, 1);
    display_list(&graph);
    bool visited[4] = {false};

    dfs(&graph, 3, visited);
    putchar('\n');
    bfs(&graph, 3);
    putchar('\n');

    delete_edge(&graph, 1, 2);
    display_list(&graph);

    add_node(&graph);
    display_list(&graph);

    delete_node(&graph, 0);
    display_list(&graph);

    free_graph(&graph);
    return 0;
}