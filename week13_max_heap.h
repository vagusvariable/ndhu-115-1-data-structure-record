#ifndef __MAX_HEAP_H__
#define __MAX_HEAP_H__

// priority queue, heap
// binary heap: complete binary tree → array

// max / min heap
// min-heap: root minimum, quick access to element with smallest value
// max-heap: root maximum, quick access to element with largest value

typedef struct {
    // array to store heap elements
    int * itemset;
    // maximum possibile size
    int capacity;
    // current number of elements
    int size;
} max_heap_t;

// interfaces
// time complexity of all except get_max(): O(log n)
// space complexity: O(n)
int init_max_heap(max_heap_t * heap, int capacity);
void destroy_max_heap(max_heap_t * heap);
int pop(max_heap_t * heap, int * result);
// O(1)
int get_max(max_heap_t * heap, int * result);
int delete_at(max_heap_t * heap, int index, int * result);
int is_max_heap(max_heap_t * heap);
int insert(max_heap_t * heap, int key);
void print_heap(max_heap_t * heap);

#endif
