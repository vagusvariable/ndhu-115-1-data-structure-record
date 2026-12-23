#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "week12_graph_adjacency_list.h"

void init_graph(graph_t * gptr, int size) {
    gptr->size = 0;
    gptr->mat = NULL;
    gptr->mat = malloc(sizeof(struct gnode) * size);
    if (gptr->mat == NULL) {
        return;
    }
    gptr->size = size;
    for (int i = 0; i < size; i++) {
        gptr->mat[i].next = NULL;
        gptr->mat[i].weight = 0;
        gptr->mat[i].data = i;
    }
}

void free_graph(graph_t * gptr) {
    struct gnode * ptr, * next;

    for (int i = 0; i < gptr->size; i++) {
        ptr = gptr->mat[i].next;
        while (ptr != NULL) {
            next = ptr->next;
            free(ptr);
            ptr = next;
        }
    }
    free(gptr->mat);
    gptr->size = 0;
}

// return the index of added node
int add_node(graph_t * gptr) {
    struct gnode * new_mat = realloc(gptr->mat, (gptr->size + 1) * sizeof(struct gnode));

    if (new_mat == NULL) {
        return -1;
    }
    gptr->mat = new_mat;
    int new_vertex = gptr->size;

    gptr->mat[new_vertex].data = new_vertex;
    gptr->mat[new_vertex].weight = 0;
    gptr->mat[new_vertex].next = NULL;
    gptr->size++;
    return new_vertex;
}

bool delete_node(graph_t * gptr, int vertex) {
    if (vertex < 0 || vertex >= gptr->size) {
        return false;
    }
    // 1. delete all outgoing edges
    struct gnode * curr = gptr->mat[vertex].next;

    while (curr != NULL) {
        struct gnode * next = curr->next;
        
        free(curr);
        curr = next;
    }
    // 2. delete all incoming edges
    for (int i = 0; i < gptr->size; i++) {
        if (i == vertex) {
            continue;
        }
        struct gnode ** curr = &gptr->mat[i].next;

        while (*curr != NULL) {
            if ((*curr)->data == vertex) {
                struct gnode * target = *curr;

                *curr = target->next;
                free(target);
            }
            else {
                curr = &(*curr)->next;
            }
        }
    }
    // 3. shift vertex array
    for (int i = vertex; i < gptr->size - 1; i++) {
        gptr->mat[i] = gptr->mat[i + 1];
        gptr->mat[i].data = i;
    }
    gptr->size--;
    // 4. update neighbor IDs
    for (int i = 0; i < gptr->size; i++) {
        curr = gptr->mat[i].next;
        while (curr != NULL) {
            if (curr->data > vertex) {
                curr->data--;
            }
            curr = curr->next;
        }
    }
    if (gptr->size == 0) {
        free(gptr->mat);
        gptr->mat = NULL;
    }
    else {
        struct gnode * new_mat = realloc(gptr->mat, gptr->size * sizeof(struct gnode));

        if (new_mat == NULL) {
            free(gptr->mat);
            gptr->mat = NULL;
            return false;
        }
        gptr->mat = new_mat;
    }
    return true;
}

// insert at head
bool add_edge(graph_t * gptr, int i, int j, int weight) {
    if (i >= gptr->size || j >= gptr->size || i < 0 || j < 0) {
        return false;
    }
    struct gnode * new_node = malloc(sizeof(*new_node));

    if (new_node == NULL) {
        return false;
    }
    new_node->weight = weight;
    new_node->data = j;
    new_node->next = gptr->mat[i].next;
    gptr->mat[i].next = new_node;
    return true;
}

bool delete_edge(graph_t * gptr, int i, int j) {
    if (i < 0 || i >= gptr->size || j < 0 || j >= gptr->size) {
        return false;
    }
    struct gnode ** curr = &gptr->mat[i].next;

    while (*curr != NULL) {
        if ((*curr)->data == j) {
            struct gnode * target = *curr;

            *curr = target->next;
            free(target);
            return true;
        }
        curr = &(*curr)->next;
    }
    return false;
}

void display_list(graph_t * gptr) {
    struct gnode * ptr;

    for (int i = 0; i < gptr->size; i++) {
        printf("%d -> ", i);
        ptr = gptr->mat[i].next;
        while (ptr != NULL) {
            printf("%d(%d) -> ", ptr->data, ptr->weight);
            ptr = ptr->next;
        }
        printf("NULL\n");
    }
}

// Depth-First Search
void dfs(graph_t * gptr, int vertex, bool * visited) {
    if (vertex < 0 || vertex >= gptr->size) {
        return;
    }
    visited[vertex] = true;
    printf("%d ", vertex);
    struct gnode * ptr = gptr->mat[vertex].next;

    while (ptr != NULL) {
        int neighbor = ptr->data;

        if (!visited[neighbor]) {
            dfs(gptr, neighbor, visited);
        }
        ptr = ptr->next;
    }
}

// Breadth-First Search
void bfs(graph_t * gptr, int start) {
    if (start < 0 || start >= gptr->size) {
        return;
    }
    bool visited[gptr->size];

    memset(visited, false, sizeof(visited));
    int queue[gptr->size];
    int front = 0;
    int rear = 0;

    queue[rear] = start;
    rear++;
    visited[start] = true;

    while (front < rear) {
        int vertex = queue[front];
        
        front++;
        printf("%d ", vertex);
        struct gnode * ptr = gptr->mat[vertex].next;

        while (ptr != NULL) {
            int neighbor = ptr->data;

            if (!visited[neighbor]) {
                queue[rear] = neighbor;
                rear++;
                visited[neighbor] = true;
            }
            ptr = ptr->next;
        }
    }
}
