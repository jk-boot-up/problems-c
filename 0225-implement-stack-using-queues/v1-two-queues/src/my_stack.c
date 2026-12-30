#include "my_stack.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct MyStack {
    Vec queue, helper; /* always emptied from the front in one go, so growable arrays will do */
    int top;
};

MyStack *my_stack_create(void) { return xcalloc(1, sizeof(MyStack)); }

void my_stack_push(MyStack *s, int x) {
    vec_push(&s->queue, x);
    s->top = x;
}

int my_stack_pop(MyStack *s) {
    int last = s->queue.data[s->queue.len - 1];
    for (int i = 0; i < s->queue.len - 1; i++) {
        s->top = s->queue.data[i];
        vec_push(&s->helper, s->top);
    }
    s->queue.len = 0;
    Vec t = s->queue; /* the queues change roles */
    s->queue = s->helper;
    s->helper = t;
    return last;
}

int my_stack_top(const MyStack *s) { return s->top; }

bool my_stack_empty(const MyStack *s) { return s->queue.len == 0; }

void my_stack_free(MyStack *s) {
    vec_free(&s->queue);
    vec_free(&s->helper);
    free(s);
}
