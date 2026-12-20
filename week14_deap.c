#include <stdlib.h>
#include <stdbool.h>
#include "week14_deap.h"

void init_deap(deap_t * heap, int capacity) {
    if (capacity < 2) {
        capacity = 2;
    }
    heap->data = malloc((capacity + 1) * sizeof(int));
    if (heap->data == NULL) {
        heap->size = 1;
        heap->capacity = 0;
        return;
    }
    heap->size = 1;
    heap->capacity = capacity;
}

void free_deap(deap_t * heap) {
    free(heap->data);
    heap->data = NULL;
    heap->size = 1;
    heap->capacity = 0;
}

static bool is_min_heap(int i) {
    while (i > 3) {
        i /= 2;
    }
    return i == 2;
}

static int get_partner(int i, int size) {
    int level_base = 1;

    while (level_base * 2 <= i) {
        level_base *= 2;
    }
    int offset = level_base / 2;
    int partner;

    if (is_min_heap(i)) {
        partner = i + offset;
    }
    else {
        partner = i - offset;
    }
    while (partner > size) {
        partner /= 2;
    }
    return partner;
}

static void trickle_up_min(deap_t * heap, int i, int val) {
    while (i > 2) {
        int parent = i / 2;

        if (heap->data[parent] <= val) {
            break;
        }
        heap->data[i] = heap->data[parent];
        i = parent;
    }
    heap->data[i] = val;
}

static void trickle_up_max(deap_t * heap, int i, int val) {
    while (i > 3) {
        int parent = i / 2;

        if (heap->data[parent] >= val) {
            break;
        }
        heap->data[i] = heap->data[parent];
        i = parent;
    }
    heap->data[i] = val;
}

static int trickle_down_min(deap_t * heap, int i, int val) {
    while (i * 2 <= heap->size) {
        int child = i * 2;

        if (child + 1 <= heap->size && heap->data[child + 1] < heap->data[child]) {
            child++;
        }
        if (val <= heap->data[child]) {
            break;
        }
        heap->data[i] = heap->data[child];
        i = child;
    }
    heap->data[i] = val;
    return i;
}

static int trickle_down_max(deap_t * heap, int i, int val) {
    while (i * 2 <= heap->size) {
        int child = i * 2;

        if (child + 2 <= heap->size && heap->data[child + 1] > heap->data[child]) {
            child++;
        }
        if (val >= heap->data[child]) {
            break;
        }
        heap->data[i] = heap->data[child];
        i = child;
    }
    heap->data[i] = val;
    return i;
}

static bool reserve_deap(deap_t * heap, int required_size) {
    if (required_size <= heap->capacity) {
        return true;
    }

    int new_capacity = heap->capacity * 2;

    while (new_capacity < required_size) {
        new_capacity *= 2;
    }
    int * new_data = realloc(heap->data, (new_capacity + 1) * sizeof(int));

    if (new_data == NULL) {
        return false;
    }
    heap->data = new_data;
    heap->capacity = new_capacity;
    return true;
}

bool insert_deap(deap_t * heap, int val) {
    if (heap->data == NULL) {
        return false;
    }
    int index = heap->size + 1;

    if (!reserve_deap(heap, index)) {
        return false;
    }
    heap->size = index;
    int partner = get_partner(index, heap->size);

    if (is_min_heap(index)) {
        if (partner > 1 && val > heap->data[partner]) {
            heap->data[index] = heap->data[partner];
            trickle_up_max(heap, partner, val);
        }
        else {
            trickle_up_min(heap, index, val);
        }
    }
    else {
        if (val < heap->data[partner]) {
            heap->data[index] = heap->data[partner];
            trickle_up_min(heap, partner, val);
        }
        else {
            trickle_up_max(heap, index, val);
        }
    }
    return true;
}

bool get_min(deap_t * heap, int * result) {
    if (heap->size < 2) {
        return false;
    }
    *result = heap->data[2];
    return true;
}

bool get_max(deap_t * heap, int * result) {
    if (heap->size < 2) {
        return false;
    }
    if (heap->size == 2) {
        *result = heap->data[2];
    }
    else {
        *result = heap->data[3];
    }
    return true;
}

bool delete_min(deap_t * heap, int * result) {
    if (heap->size < 2) {
        return false;
    }
    *result = heap->data[2];

    if (heap->size == 2) {
        heap->size = 1;
        return true;
    }
    int val = heap->data[heap->size];
    
    heap->size--;
    int index = trickle_down_min(heap, 2, val);
    int partner = get_partner(index, heap->size);

    if (partner > 1 && heap->data[index] > heap->data[partner]) {
        int temp = heap->data[index];
        
        heap->data[index] = heap->data[partner];
        heap->data[partner] = temp;
        trickle_up_max(heap, partner, heap->data[partner]);
    }
    return true;
}

bool delete_max(deap_t * heap, int * result) {
    if (heap->size < 2) {
        return false;
    }
    if (heap->size == 2) {
        *result = heap->data[2];
        heap->size = 1;
        return true;
    }
    *result = heap->data[3];
    if (heap->size == 3) {
        heap->size = 2;
        return true;
    }
    int val = heap->data[heap->size];

    heap->size--;
    int index = trickle_down_max(heap, 3, val);
    int partner = get_partner(index, heap->size);

    if (heap->data[index] < heap->data[partner]) {
        int temp = heap->data[index];
        
        heap->data[index] = heap->data[partner];
        heap->data[partner] = temp;
        trickle_up_min(heap, partner, heap->data[partner]);
    }
    return true;
}
