#include "custom_stack.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

struct CustomStack {
    int max_size, size;
    int values[];
};

CustomStack *custom_stack_create(int max_size) {
    CustomStack *s = xmalloc(sizeof *s + (size_t)max_size * sizeof s->values[0]);
    s->max_size = max_size;
    s->size = 0;
    return s;
}

void custom_stack_push(CustomStack *s, int x) {
    if (s->size < s->max_size) s->values[s->size++] = x;
}

int custom_stack_pop(CustomStack *s) { return s->size == 0 ? -1 : s->values[--s->size]; }

void custom_stack_increment(CustomStack *s, int k, int val) {
    for (int i = 0; i < imin(k, s->size); i++) s->values[i] += val;
}

void custom_stack_free(CustomStack *s) { free(s); }
