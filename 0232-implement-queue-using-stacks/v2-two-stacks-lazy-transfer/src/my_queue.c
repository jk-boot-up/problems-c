#include "my_queue.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct MyQueue {
    Vec in, out; /* two stacks: the newest number is on top of in, the oldest on top of out */
};

MyQueue *my_queue_create(void) { return xcalloc(1, sizeof(MyQueue)); }

void my_queue_push(MyQueue *q, int x) { vec_push(&q->in, x); }

int my_queue_peek(MyQueue *q) {
    if (q->out.len == 0) {
        while (q->in.len > 0) vec_push(&q->out, vec_pop(&q->in));
    }
    return vec_top(&q->out);
}

int my_queue_pop(MyQueue *q) {
    my_queue_peek(q);
    return vec_pop(&q->out);
}

bool my_queue_empty(const MyQueue *q) { return q->in.len == 0 && q->out.len == 0; }

void my_queue_free(MyQueue *q) {
    vec_free(&q->in);
    vec_free(&q->out);
    free(q);
}
