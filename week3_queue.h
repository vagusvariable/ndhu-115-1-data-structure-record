#ifndef __QUEUE_H_
#define __QUEUE_H_

#define QUEUE_OK        0
#define QUEUE_FULL      -1
#define QUEUE_EMPTY     -2
#define QUEUE_FAIL      -3

typedef struct queue {
    int * elements;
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
int enqueue(queue_t * queue_ptr, int x);
// check if queue is empty, return QUEUE_EMPTY; else retrive the element at front index, move front = (front + 1) % capacity, size--, and return the removed element
// return_value = front of queue and return QUEUE_OK if queue is not empty, return QUEUE_EMPTY otherwise
int dequeue(queue_t * queue_ptr, int * return_value);
// return 1 if queue is full
int is_full(queue_t * queue_ptr);
// return 1 if queue is empty
int is_empty(queue_t * queue_ptr);
// return 1 if x in queue
int is_exist(queue_t * queue_ptr, int x);

#endif