#include "min_stack.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

struct MinStack {
    Vec values;
    Vec mins; /* mins.data[i] is the minimum of values.data[0..i] */
};

MinStack *min_stack_create(void) { return xcalloc(1, sizeof(MinStack)); }

void min_stack_push(MinStack *s, int val) {
    int min = s->values.len == 0 ? val : imin(val, vec_top(&s->mins));
    vec_push(&s->values, val);
    vec_push(&s->mins, min);
}

void min_stack_pop(MinStack *s) {
    vec_pop(&s->values);
    vec_pop(&s->mins);
}

int min_stack_top(const MinStack *s) { return vec_top(&s->values); }

int min_stack_get_min(const MinStack *s) { return vec_top(&s->mins); }

void min_stack_free(MinStack *s) {
    vec_free(&s->values);
    vec_free(&s->mins);
    free(s);
}
