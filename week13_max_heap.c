// enqueue, dequeue通常用在一般 FIFO queue
#include <stdio.h>
#include <stdlib.h>
#include "week13_max_heap.h"

// get parent index
static inline int get_parent(int index) {
    return (index - 1) / 2;
}

// get left child index
static inline int get_left_child(int index) {
    return 2 * index + 1;
}

// get right child index
static inline int get_right_child(int index) {
    return 2 * index + 2;
}

// swap two elements
static inline void swap(int * a, int * b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int init_max_heap(max_heap_t * heap, int capacity) {
    if (heap == NULL) {
        return 0;
    }
    heap->itemset = NULL;
    heap->capacity = 0;
    heap->size = 0;
    if (capacity <= 0) {
        return 0;
    }
    heap->itemset = malloc(capacity * sizeof(int));
    if (heap->itemset == NULL) {
        return 0;
    }
    heap->capacity = capacity;
    return 1;
}

void destroy_max_heap(max_heap_t * heap) {
    if (heap) {
        free(heap->itemset);
        heap->itemset = NULL;
        heap->size = 0;
        heap->capacity = 0;
    }
}

static void shift_up(max_heap_t * heap, int index) {
    while (index > 0) {
        int parent = get_parent(index);

        if (heap->itemset[parent] >= heap->itemset[index]) {
            break;
        }
        swap(&heap->itemset[parent], &heap->itemset[index]);
        index = parent;
    }
}

// heapify a subtree with root at given index
static void shift_down(max_heap_t * heap, int index) {
    int largest = index;
    int left = get_left_child(index);
    int right = get_right_child(index);

    // check if left child exists and is greater than root
    if (left < heap->size && heap->itemset[left] > heap->itemset[largest]) {
        largest = left;
    }
    // check if right child exists and is greater than root
    if (right < heap->size && heap->itemset[right] > heap->itemset[largest]) {
        largest = right;
    }
    // if root is not largest
    if (largest != index) {
        swap(&heap->itemset[index], &heap->itemset[largest]);
        shift_down(heap, largest);
    }
}

// // iterative
// static void shift_down(max_heap_t * heap, int index) {
//     while (1) {
//         int largest = index;
//         int left = get_left_child(index);
//         int right = get_right_child(index);

//         if (left < heap->size && heap->itemset[left] > heap->itemset[largest]) {
//             largest = left;
//         }
//         if (right < heap->size && heap->itemset[right] > heap->itemset[largest]) {
//             largest = right;
//         }
//         if (largest == index) {
//             break;
//         }
//         swap(&heap->itemset[index], &heap->itemset[largest]);
//         index = largest;
//     }
// }

// delete
int pop(max_heap_t * heap, int * result) {
    if (heap == NULL || heap->itemset == NULL || 
        result == NULL || heap->size <= 0) {
        return 0;
    }
    *result = heap->itemset[0];
    heap->itemset[0] = heap->itemset[heap->size - 1];
    heap->size--;
    if (heap->size > 0) {
        shift_down(heap, 0);
    }
    return 1;
}

int get_max(max_heap_t * heap, int * result) {
    if (heap == NULL || heap->itemset == NULL ||
        heap->size <= 0 || result == NULL) {
        return 0;
    }
    *result = heap->itemset[0];
    return 1;
}

int delete_at(max_heap_t * heap, int index, int * result) {
    if (heap == NULL || heap->itemset == NULL || 
        result == NULL || index < 0 || index >= heap->size) {
        return 0;
    }
    *result = heap->itemset[index];

    swap(&heap->itemset[index], &heap->itemset[heap->size - 1]);
    heap->size--;
    // the deleted element was already the last element
    if (index == heap->size) {
        return 1;
    }
    // new > parent
    if (index > 0 && heap->itemset[index] > heap->itemset[get_parent(index)]) {
        shift_up(heap, index);
    }
    // new may be smaller than child
    else {
        shift_down(heap, index);
    }
    return 1;
}

int is_max_heap(max_heap_t * heap) {
    if (heap == NULL || heap->itemset == NULL) {
        return 0;
    }
    // (heap->size / 2) - 1
    // i <= (heap->size - 2) / 2 可能 -1
    for (int i = 0; i < heap->size / 2; i++) {
        int left = get_left_child(i);
        int right = get_right_child(i);

        // if left child is greater, return false
        if (left < heap->size && heap->itemset[i] < heap->itemset[left]) {
            return 0;
        }
        // if right child is greater, return false
        if (right < heap->size && heap->itemset[i] < heap->itemset[right]) {
            return 0;
        }
    }
    return 1;
}

// push?
int insert(max_heap_t * heap, int key) {
    if (heap == NULL || heap->itemset == NULL || 
        heap->size >= heap->capacity) {
        return 0;
    }
    // insert at the end
    int index = heap->size;

    heap->itemset[index] = key;
    heap->size++;
    shift_up(heap, index);
    return 1;
}

void print_heap(max_heap_t * heap) {
    if (heap == NULL || heap->itemset == NULL) {
        return;
    }
    for (int i = 0; i < heap->size; i++) {
        printf("%d", heap->itemset[i]);
        if (i < heap->size - 1) {
            putchar(' ');
        }
    }
    putchar('\n');
}
