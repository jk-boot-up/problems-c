#include "my_queue.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct MyQueue {
    Vec stack;  /* the oldest number on top */
    Vec helper; /* only used during a push */
};

MyQueue *my_queue_create(void) { return xcalloc(1, sizeof(MyQueue)); }

void my_queue_push(MyQueue *q, int x) {
    while (q->stack.len > 0) vec_push(&q->helper, vec_pop(&q->stack));
    vec_push(&q->stack, x);
    while (q->helper.len > 0) vec_push(&q->stack, vec_pop(&q->helper));
}

int my_queue_pop(MyQueue *q) { return vec_pop(&q->stack); }

int my_queue_peek(MyQueue *q) { return vec_top(&q->stack); }

bool my_queue_empty(const MyQueue *q) { return q->stack.len == 0; }

void my_queue_free(MyQueue *q) {
    vec_free(&q->stack);
    vec_free(&q->helper);
    free(q);
}
