#include "my_stack.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

struct MyStack { /* a queue in a ring: after the last place comes place 0 */
    int *data;
    int cap, head, size;
};

MyStack *my_stack_create(void) { return xcalloc(1, sizeof(MyStack)); }

static int poll(MyStack *s) {
    int x = s->data[s->head];
    s->head = (s->head + 1) % s->cap;
    s->size--;
    return x;
}

static void add(MyStack *s, int x) {
    if (s->size == s->cap) {
        int cap = s->cap ? 2 * s->cap : 8, *data = xmalloc((size_t)cap * sizeof *data);
        for (int i = 0; i < s->size; i++) data[i] = s->data[(s->head + i) % s->cap];
        free(s->data);
        *s = (MyStack){data, cap, 0, s->size};
    }
    s->data[(s->head + s->size++) % s->cap] = x;
}

void my_stack_push(MyStack *s, int x) {
    add(s, x);
    for (int i = 1; i < s->size; i++) { /* bring the new number to the front */
        int first = poll(s);
        add(s, first);
    }
}

int my_stack_pop(MyStack *s) { return poll(s); }

int my_stack_top(const MyStack *s) { return s->data[s->head]; }

bool my_stack_empty(const MyStack *s) { return s->size == 0; }

void my_stack_free(MyStack *s) {
    free(s->data);
    free(s);
}
