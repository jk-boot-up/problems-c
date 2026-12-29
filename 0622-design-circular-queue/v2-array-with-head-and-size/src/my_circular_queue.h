#ifndef MY_CIRCULAR_QUEUE_H
#define MY_CIRCULAR_QUEUE_H

#include <stdbool.h>

/* A queue with room for a fixed number of values. Release it with my_circular_queue_free. */
typedef struct MyCircularQueue MyCircularQueue;

MyCircularQueue *my_circular_queue_create(int k);
/* Appends a value; returns false if the queue is full. */
bool my_circular_queue_enqueue(MyCircularQueue *q, int value);
/* Removes the first value; returns false if the queue is empty. */
bool my_circular_queue_dequeue(MyCircularQueue *q);
/* Return the first and the last value, or -1 if the queue is empty. */
int my_circular_queue_front(const MyCircularQueue *q);
int my_circular_queue_rear(const MyCircularQueue *q);
bool my_circular_queue_is_empty(const MyCircularQueue *q);
bool my_circular_queue_is_full(const MyCircularQueue *q);
void my_circular_queue_free(MyCircularQueue *q);

#endif
