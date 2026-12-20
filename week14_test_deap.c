#include <stdio.h>
#include "week14_deap.h"

int main(void) {
    deap_t heap;

    init_deap(&heap, 4);
    int values[] = {5, 45, 10, 8, 25, 40, 15, 19, 9, 30, 20};

    for (int i = 0; i < 11; i++) {
        insert_deap(&heap, values[i]);
    }
    insert_deap(&heap, 4);
    insert_deap(&heap, 30);
    int result;

    if (get_min(&heap, &result)) {
        printf("Min: %d\n", result);
    }
    if (get_max(&heap, &result)) {
        printf("Max: %d\n", result);
    }
    delete_min(&heap, &result);
    printf("Delete Min: %d\n", result);
    delete_max(&heap, &result);
    printf("Delete Max: %d\n", result);
    if (get_min(&heap, &result)) {
        printf("New Min: %d\n", result);
    }
    if (get_max(&heap, &result)) {
        printf("New Max: %d\n", result);
    }
    free_deap(&heap);
    return 0;
}