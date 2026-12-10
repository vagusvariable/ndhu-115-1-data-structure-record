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
    free_graph(&graph);
    return 0;
}