#ifndef __MIN_MAX_HEAP_H__
#define __MIN_MAX_HEAP_H__

typedef struct {
    // array to store heap elements
    int *itemset;
    // maximum possible size
    int capacity;
    // current number of elements
    int size;
} min_max_heap_t;

// interfaces
int init_min_max_heap(min_max_heap_t * heap, int capacity);
int destroy_heap(min_max_heap_t * heap);
int insert(min_max_heap_t * heap, int key);
int pop_min(min_max_heap_t * heap, int * result);
int pop_max(min_max_heap_t * heap, int * result);
void print_heap(const min_max_heap_t * heap);

#endif
