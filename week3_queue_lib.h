#ifndef __QUEUE_LIB_H_
#define __QUEUE_LIB_H_

#define QUEUE_OK        0
#define QUEUE_FULL      -1
#define QUEUE_EMPTY     -2
#define QUEUE_FAIL      -3

typedef struct queue {
    void ** elements;
    int front;
    // int rear;
    unsigned int size;      // number node in queue
    unsigned int capacity;  // sizeof elements
} queue_t;

// interface (operation of queue)

// return QUEUE_FAIL if malloc error
int init(queue_t * queue_ptr, int capacity);
// check if queue is full, return QUEUE_FULL; else calculate rear = (front + size) % capacity and insert value at rear index, size++
// return QUEUE_FULL if error
int enqueue(queue_t * queue_ptr, void *);
// check if queue is empty, return NULL and error_code = QUEUE_EMPTY; else retrive the element at front index, move front = (front + 1) % capacity, size--, and return the removed element
// return front of queue and error_code = QUEUE_OK if queue is not empty
void * dequeue(queue_t * queue_ptr, int * error_code);
// return 1 if queue is full
int is_full(const queue_t * queue_ptr);
// return 1 if queue is empty
int is_empty(const queue_t * queue_ptr);
// return 1 if x in queue
// compare_func return 0 if key of element_node == x
int is_exist(const queue_t * queue_ptr, void * x, int (*compare_func)(void * element_node, void * x));

#endif