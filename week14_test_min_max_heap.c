#include <stdio.h>
#include "week14_min_max_heap.h"

int main() {
    min_max_heap_t h;

    init_min_max_heap(&h, 64);
    int arr1[] = {7, 70, 40, 30, 9, 10, 15, 45, 50, 30, 20, 12};

    for (int i = 0; i < 12; i++) {
        insert(&h, arr1[i]);
    }
    print_heap(&h);
    
    insert(&h, 5);
    insert(&h, 20);
    insert(&h, 1);
    insert(&h, 80);
    print_heap(&h);
    destroy_heap(&h);

    init_min_max_heap(&h, 64);
    int arr2[] = {7, 50, 40, 12, 9, 10, 15, 45, 30, 32, 20};
    for (int i = 0; i < 11; i++) {
        insert(&h, arr2[i]);
    }
    print_heap(&h);
    
    insert(&h, 8);
    insert(&h, 16);
    insert(&h, 33);
    insert(&h, 46);
    insert(&h, 61);
    insert(&h, 5);
    insert(&h, 13);
    print_heap(&h);

    int result;

    pop_min(&h, &result);
    printf("pop min: %d\n", result);
    for (int i = 0; i < 5; i++) {
        pop_max(&h, &result);
        printf("pop max: %d\n", result);
    }
    print_heap(&h);
    destroy_heap(&h);
    return 0;
}