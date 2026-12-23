#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "week14_min_max_heap.h"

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

// 4 * i + 3
// get leftmost grandchild index
static inline int get_left_grandchild(int i) {
    return get_left_child(get_left_child(i));
}

// swap two elements
static inline void swap(int * a, int * b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static inline int is_min_level(int i) {
    return ((int)floor(log2(i + 1))) % 2 == 0;

    // int level = 0;
    // int index = i + 1;
    
    // while (index > 1) {
    //     index >>= 1;
    //     level++;
    // }
    // return level % 2 == 0;
}

int init_min_max_heap(min_max_heap_t * heap, int capacity) {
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

int destroy_heap(min_max_heap_t * heap) {
    if (heap == NULL) {
        return 0;
    }
    free(heap->itemset);
    heap->itemset = NULL;
    heap->capacity = 0;
    heap->size = 0;
    return 1;
}

// min level: 
// top: smaller, down: larger
static void verify_min(min_max_heap_t * heap, int i) {
    int curr = i;

    while (curr >= 3) {
        int grandparent = (curr - 3) / 4;

        if (heap->itemset[curr] >= heap->itemset[grandparent]) {
            break;
        }
        swap(&heap->itemset[curr], &heap->itemset[grandparent]);
        curr = grandparent;
    }
}

// max level:
// top: larger, down: smaller
static void verify_max(min_max_heap_t * heap, int i) {
    int curr = i;

    while (curr >= 3) {
        int grandparent = (curr - 3) / 4;
        
        if (heap->itemset[curr] <= heap->itemset[grandparent]) {
            break;
        }
        swap(&heap->itemset[curr], &heap->itemset[grandparent]);
        curr = grandparent;
    }
}

// parent ([p]) and key ([i])
// insert at last, i = last
// if p min level
//     if key < parent
//         swap parent, key ([p], [i])
//         key at min level ([p])
//         update min level
//     else (key >= parent)
//         key at max level ([i])
//         update max level
// else p max level
//     if key > parent
//         swap parent, key ([p], [i])
//         key at max level ([p])
//         update max level
//     else (key <= parent)
//         key at min level ([i])
//         update min level
int insert(min_max_heap_t * heap, int key) {
    if (heap == NULL || heap->itemset == NULL ||
        heap->size >= heap->capacity || heap->size < 0) {
        return 0;
    }
    heap->itemset[heap->size] = key;
    heap->size++;
    // root has no parent
    if (heap->size == 1) {
        return 1;
    }
    int i = heap->size - 1;
    int parent = get_parent(i);

    if (is_min_level(parent)) {
        if (key < heap->itemset[parent]) {
            swap(&heap->itemset[i], &heap->itemset[parent]);
            verify_min(heap, parent);
        }
        else {
            verify_max(heap, i);
        }
    }
    else {
        if (key > heap->itemset[parent]) {
            swap(&heap->itemset[i], &heap->itemset[parent]);
            verify_max(heap, parent);
        }
        else {
            verify_min(heap, i);
        }
    }
    return 1;
}

// pop_min, pop_max
// 1. remove the required element
//    decrease heap size
//    store last element in temp
   
// (1) heap only 1 element
// (2) the removed element was already the last element

// 2. trickle down to restore min-max heap property

// (3) find extremum among descendants
// (A) has no children

// (a) violate the property
// (b) no violation
// (B) extremum is a child (has children no grandchildren
// (C) extremum is a grandchild (has grandchildren

// size 0 | 1 | 2   3 | 4   5 ...
// index    0 | 1 | 2   3 | 4 ... 

// level 0 min level, root
// pop_min(heap, result):
//     if arguments are invalid:
//         return FAIL
//     result = heap[0]
//     decrease heap size
//     if heap is now empty
//         return SUCCESS
//     temp = last element
//     i = 0
//     while 1:
//         find the smallest among:
//             children of i
//             grandchildren of i
//         if no descendants exist:
//             heap[i] = temp
//             break;
//         if smallest descendant >= temp:
//             heap[i] = temp
//             break
//         heap[i] = smallest descendant
//         if smallest descendant is a child:
//             heap[smallest descendant] = temp
//             break
//         // small descendant is a grandchild    
//         else
//             if temp > parent(smallest descendant):
//                 swap(temp, parent(smallest descendant))
//             i = smallest descendent
//     return SUCCESS
int pop_min(min_max_heap_t * heap, int * result) {
    if (heap == NULL || heap->itemset == NULL || 
        result == NULL || heap->size <= 0) {
        return 0;
    }
    // 1.
    *result = heap->itemset[0];
    heap->size--;
    // (1) (2)
    if (heap->size == 0) {
        return 1;
    }
    int temp = heap->itemset[heap->size];
    // 2.
    int i = 0;

    while (1) {
        int left_child = get_left_child(i);

        // (A)
        if (left_child >= heap->size) {
            heap->itemset[i] = temp;
            break;
        }
        int right_child = get_right_child(i);
        int leftmost_grandchild = get_left_grandchild(i);
        // (3)
        int min_i = left_child;

        // find the smallest among children
        if (right_child < heap->size && heap->itemset[right_child] < heap->itemset[min_i]) {
            min_i = right_child;
        }
        // find the smallest among grandchildren
        for (int j = leftmost_grandchild; j < leftmost_grandchild + 4 && j < heap->size; j++) {
            if (heap->itemset[j] < heap->itemset[min_i]) {
                min_i = j;
            }
        }
        // (b)
        if (heap->itemset[min_i] >= temp) {
            heap->itemset[i] = temp;
            break;
        }
        // (a)
        heap->itemset[i] = heap->itemset[min_i];
        // (B)
        if (min_i < leftmost_grandchild) {
            heap->itemset[min_i] = temp;
            break;
        }
        // (C)
        int parent = get_parent(min_i);

        if (temp > heap->itemset[parent]) {
            swap(&temp, &heap->itemset[parent]);
        }
        i = min_i;
    }
    return 1;
}

// level 1 max level, one of root's children
// pop_max(heap, result):
//     if arguments s are invalid:
//         return FAIL
//     if heap size == 1:
//         result = heap[0]
//         decrease heap size
//         return SUCCESS
//     i = index of larger child of root
//     result = heap[i]
//     decrease heap size
//     if i is now outside heap:
//         return SUCESS
//     temp = last element
//     while 1:
//         find the largest among:
//             children of i
//             grandchildren of i
//         if no descendants exist:
//             heap[i] = temp
//             break
//         if largest descendant <= temp:
//             heap[i] = temp
//             break
//         heap[i] = largest descendant
//         if largest descendant is a child:
//             heap[largest descendant] = temp
//             break
//         // largest descendant is a grandchild
//         else
//             if temp < parent(largest descendant):
//                 swap(temp, parent(largest descendant))
//             i = largest descendant
//     return SUCCESS
int pop_max(min_max_heap_t * heap, int * result) {
    if (heap == NULL || heap->itemset == NULL || 
        result == NULL || heap->size <= 0) {
        return 0;
    }
    // 1.
    // (1)
    if (heap->size == 1) {
        *result = heap->itemset[0];
        heap->size--;
        return 1;
    }
    int left_child = get_left_child(0);
    int right_child = get_right_child(0);
    int i;

    if (right_child < heap->size) {
        i = heap->itemset[left_child] > heap->itemset[right_child] ? left_child : right_child;
    }
    else {
        i = left_child;
    }
    *result = heap->itemset[i];
    heap->size--;
    // (2)
    if (i == heap->size) {
        return 1;
    }
    int temp = heap->itemset[heap->size];

    // 2.
    while (1) {
        left_child = get_left_child(i);
        // (A)
        if (left_child >= heap->size) {
            heap->itemset[i] = temp;
            break;
        }
        right_child = get_right_child(i);
        int leftmost_grandchild = get_left_grandchild(i);
        // (3)
        int max_i = left_child;

        // find the largest among children
        if (right_child < heap->size && heap->itemset[right_child] > heap->itemset[max_i]) {
            max_i = right_child;
        }
        // find the largest among grandchildren
        for (int j = leftmost_grandchild; j < leftmost_grandchild + 4 && j < heap->size; j++) {
            if (heap->itemset[j] > heap->itemset[max_i]) {
                max_i = j;
            }
        }
        // (b)
        if (heap->itemset[max_i] <= temp) {
            heap->itemset[i] = temp;
            break;
        }
        // (a)
        heap->itemset[i] = heap->itemset[max_i];
        // (B)
        if (max_i < leftmost_grandchild) {
            heap->itemset[max_i] = temp;
            break;
        }
        // (C)
        int parent = get_parent(max_i);

        if (temp < heap->itemset[parent]) {
            swap(&temp, &heap->itemset[parent]);
        }
        i = max_i;
    }
    return 1;
}

void print_heap(const min_max_heap_t * heap) {
    for (int i = 0; i < heap->size; i++) {
        if (i > 0) {
            putchar(' ');
        }
        printf("%d", heap->itemset[i]);
    }
    putchar('\n');
}
