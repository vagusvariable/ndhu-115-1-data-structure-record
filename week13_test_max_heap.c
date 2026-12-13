#include <stdio.h>
#include "week13_max_heap.h"

int main() {
    max_heap_t h;

    init_max_heap(&h, 9);
    // William's method
    // O(n log n), each insertion O(log n)
    insert(&h, 45);
    insert(&h, 20);
    insert(&h, 14);
    insert(&h, 12);
    insert(&h, 31);
    insert(&h, 7);
    insert(&h, 11);
    insert(&h, 13);
    insert(&h, 7);
    // another way to build a max-heap:
    // given a complete binary tree, either 
    // -> shift_down(), bottom-up, O(n), size/2-1..0 (only non-leaf node)
    // -> shift_up(), top-down, O(n log n), 1..size - 1, like insert()
    printf("Max heap after insertions:\n");
    print_heap(&h);
    int temp;

    if (get_max(&h, &temp)) {
        printf("Current max element: %d\n", temp);
    }
    if (pop(&h, &temp)) {
        printf("Max heap after extracting max:\n");
        print_heap(&h);
    }
    int i = 1;

    if (delete_at(&h, i, &temp)) {
        printf("Max heap after deleting the element of index %d:\n", i);
        print_heap(&h);
    }
    destroy_max_heap(&h);
    return 0;
}