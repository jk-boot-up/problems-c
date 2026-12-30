#include "my_circular_queue.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

struct MyCircularQueue {
    int capacity, head, size;
    int data[];
};

MyCircularQueue *my_circular_queue_create(int k) {
    MyCircularQueue *q = xmalloc(sizeof *q + (size_t)k * sizeof q->data[0]);
    q->capacity = k;
    q->head = q->size = 0;
    return q;
}

bool my_circular_queue_enqueue(MyCircularQueue *q, int value) {
    if (my_circular_queue_is_full(q)) return false;
    q->data[(q->head + q->size++) % q->capacity] = value;
    return true;
}

bool my_circular_queue_dequeue(MyCircularQueue *q) {
    if (my_circular_queue_is_empty(q)) return false;
    q->head = (q->head + 1) % q->capacity;
    q->size--;
    return true;
}

int my_circular_queue_front(const MyCircularQueue *q) { return q->size == 0 ? -1 : q->data[q->head]; }

int my_circular_queue_rear(const MyCircularQueue *q) {
    return q->size == 0 ? -1 : q->data[(q->head + q->size - 1) % q->capacity];
}

bool my_circular_queue_is_empty(const MyCircularQueue *q) { return q->size == 0; }

bool my_circular_queue_is_full(const MyCircularQueue *q) { return q->size == q->capacity; }

void my_circular_queue_free(MyCircularQueue *q) { free(q); }
