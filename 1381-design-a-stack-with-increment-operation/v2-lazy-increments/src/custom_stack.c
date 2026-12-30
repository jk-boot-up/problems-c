#include "custom_stack.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int value;
    int add; /* still to be added to this value and to all below */
} Entry;

struct CustomStack {
    int max_size, size;
    Entry entries[];
};

CustomStack *custom_stack_create(int max_size) {
    CustomStack *s = xmalloc(sizeof *s + (size_t)max_size * sizeof s->entries[0]);
    s->max_size = max_size;
    s->size = 0;
    return s;
}

void custom_stack_push(CustomStack *s, int x) {
    if (s->size < s->max_size) s->entries[s->size++] = (Entry){x, 0};
}

int custom_stack_pop(CustomStack *s) {
    if (s->size == 0) return -1;
    Entry top = s->entries[--s->size];
    if (s->size > 0) s->entries[s->size - 1].add += top.add;
    return top.value + top.add;
}

void custom_stack_increment(CustomStack *s, int k, int val) {
    int top = imin(k, s->size) - 1;
    if (top >= 0) s->entries[top].add += val;
}

void custom_stack_free(CustomStack *s) { free(s); }
