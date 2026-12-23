#ifndef __DEAP_H__
#define __DEAP_H__
#include <stdbool.h>

// deap
// complete binary tree
// 1 based indexing
// index [0] and [1] 不使用，作為空位
// Min Heap 放在左半邊
// Max Heap 放在右半邊。
// root 的兩個 child 分別是 Min Heap [2] 和 Max Heap [3] 的 root
// corresponding node rule: min node ≤ corresponding max node
// 如果對應位置超出目前 heap 的大小，就往上找對應節點的 parent，直到找到存在的節點

// get min: O(1)
// get max: O(1)
// insert: O(log n)
// delete min: O(log n)
// delete max: O(log n)

typedef struct {
    int * data;
    int size;
    int capacity;
} deap_t;

void init_deap(deap_t * heap, int capacity);
void free_deap(deap_t * heap);
bool insert_deap(deap_t * heap, int val);
bool get_min(deap_t * heap, int * result);
bool get_max(deap_t * heap, int * result);
bool delete_min(deap_t * heap, int * result);
bool delete_max(deap_t * heap, int * result);

#endif
