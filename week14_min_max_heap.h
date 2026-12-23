#ifndef __MIN_MAX_HEAP_H__
#define __MIN_MAX_HEAP_H__

// min-max heap
// complete binary tree → array
// level依序由 min / max heap 交互出現
// minimum: root (level 0), level 0 min level
// maximum: 第二層(level 1)的其中一個, level 1 max level
// 越下層 min level 越大
// 越下層 max level 越小
// node x in min level, namely, 以 x 為 root 的 subtree 中，x 是最小值
// node x in max level, namely, 以 x 為 root 的 subtree 中，x 是最大值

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
