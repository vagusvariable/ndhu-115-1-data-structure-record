#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "week3_queue.h"

// return QUEUE_FAIL if malloc error
int init(queue_t * queue_ptr, int capacity) {
    if (capacity > 0) {
        queue_ptr->elements = (int*)malloc(capacity * sizeof(int));
        if (queue_ptr->elements == NULL) {
            return QUEUE_FAIL;
        }
        memset(queue_ptr->elements, -1, capacity * sizeof(int));
        queue_ptr->front = 0;
        queue_ptr->size = 0;
        queue_ptr->capacity = capacity;
        return QUEUE_OK;
    }
    return QUEUE_FAIL;
}

// check if queue is full, return QUEUE_FULL; else calculate rear = (front + size) % capacity and insert value at rear index, size++
// return QUEUE_FULL if error
int enqueue(queue_t * queue_ptr, int x) {
    if (!is_full(queue_ptr)) {
        int rear = (queue_ptr->front + queue_ptr->size) % queue_ptr->capacity;

        queue_ptr->elements[rear] = x;
        queue_ptr->size++;
        return QUEUE_OK;
    }
    return QUEUE_FULL;
}

// check if queue is empty, return QUEUE_EMPTY; else retrive the element at front index, move front = (front + 1) % capacity, size--, and return the removed element
// return_value = front of queue and return QUEUE_OK if queue is not empty, return QUEUE_EMPTY otherwise
int dequeue(queue_t * queue_ptr, int * return_value) {
    if (!is_empty(queue_ptr)) {
        *return_value = queue_ptr->elements[queue_ptr->front];
        queue_ptr->front = (queue_ptr->front + 1) % queue_ptr->capacity;
        queue_ptr->size--;
        return QUEUE_OK;
    }
    return QUEUE_EMPTY;
}

// return 1 if queue is full
int is_full(queue_t * queue_ptr) {
    return (queue_ptr != NULL && (queue_ptr->size >= queue_ptr->capacity));
    // return (queue_ptr > 0 && (queue_ptr->size >= queue_ptr->capacity));
}

// return 1 if queue is empty
int is_empty(queue_t * queue_ptr) {
    return (queue_ptr != NULL && queue_ptr->size == 0);
}

// return 1 if x in queue
int is_exist(queue_t * queue_ptr, int x) {
    if (queue_ptr == NULL) {
        return 0;
    }
    int i = queue_ptr->front;
    const int size = queue_ptr->size;
    const int capacity = queue_ptr->capacity;

    for (int count = 0; count < size; count++) {
        if (queue_ptr->elements[i] == x) {
            return 1;
        }
        i = (i + 1) % capacity;
    }
    return 0;
}
