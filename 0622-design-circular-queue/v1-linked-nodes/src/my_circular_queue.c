#include "my_circular_queue.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

typedef struct Node {
    int value;
    struct Node *next;
} Node;

struct MyCircularQueue {
    int capacity, size;
    Node *head, *tail;
};

MyCircularQueue *my_circular_queue_create(int k) {
    MyCircularQueue *q = xcalloc(1, sizeof *q);
    q->capacity = k;
    return q;
}

bool my_circular_queue_enqueue(MyCircularQueue *q, int value) {
    if (my_circular_queue_is_full(q)) return false;
    Node *node = xmalloc(sizeof *node);
    *node = (Node){value, NULL};
    if (q->size++ == 0) q->head = node;
    else q->tail->next = node;
    q->tail = node;
    return true;
}

bool my_circular_queue_dequeue(MyCircularQueue *q) {
    if (my_circular_queue_is_empty(q)) return false;
    Node *gone = q->head;
    q->head = gone->next;
    q->size--;
    free(gone);
    return true;
}

int my_circular_queue_front(const MyCircularQueue *q) { return q->size == 0 ? -1 : q->head->value; }

int my_circular_queue_rear(const MyCircularQueue *q) { return q->size == 0 ? -1 : q->tail->value; }

bool my_circular_queue_is_empty(const MyCircularQueue *q) { return q->size == 0; }

bool my_circular_queue_is_full(const MyCircularQueue *q) { return q->size == q->capacity; }

void my_circular_queue_free(MyCircularQueue *q) {
    while (my_circular_queue_dequeue(q)) {
    }
    free(q);
}
