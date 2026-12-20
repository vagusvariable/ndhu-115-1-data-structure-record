#ifndef __DEAP_H__
#define __DEAP_H__
#include <stdbool.h>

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
