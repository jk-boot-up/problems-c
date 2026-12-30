#include "min_stack.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

struct MinStack {
    Vec values;
};

MinStack *min_stack_create(void) { return xcalloc(1, sizeof(MinStack)); }

void min_stack_push(MinStack *s, int val) { vec_push(&s->values, val); }

void min_stack_pop(MinStack *s) { vec_pop(&s->values); }

int min_stack_top(const MinStack *s) { return vec_top(&s->values); }

int min_stack_get_min(const MinStack *s) {
    int min = s->values.data[0];
    for (int i = 1; i < s->values.len; i++) min = imin(min, s->values.data[i]);
    return min;
}

void min_stack_free(MinStack *s) {
    vec_free(&s->values);
    free(s);
}
