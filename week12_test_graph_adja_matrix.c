#include "week12_graph_adjacency_matrix.h"

int main() {
    graph_t graph;

    init_graph(&graph, 4);

    add_edge(&graph, 0, 1, 1);
    add_edge(&graph, 1, 0, 1);
    add_edge(&graph, 0, 2, 1);
    add_edge(&graph, 2, 0, 1);
    add_edge(&graph, 1, 2, 1);
    add_edge(&graph, 2, 1, 1);
    add_edge(&graph, 2, 3, 1);
    add_edge(&graph, 3, 2, 1);
    display_matrix(&graph);

    delete_edge(&graph, 1, 2);
    display_matrix(&graph);

    add_node(&graph);
    display_matrix(&graph);

    delete_node(&graph, 0);
    display_matrix(&graph);

    free_graph(&graph);
    return 0;
}