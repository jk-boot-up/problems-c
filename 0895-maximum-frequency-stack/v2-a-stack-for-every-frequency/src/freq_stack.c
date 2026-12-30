#include "freq_stack.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "vec.h"

struct FreqStack {
    HashMap count;
    Vec2 layers; /* layers.data[f - 1]: the values that came for the f-th time */
};

FreqStack *freq_stack_create(void) { return xcalloc(1, sizeof(FreqStack)); }

void freq_stack_push(FreqStack *s, int val) {
    int f = (int)++*map_at(&s->count, val);
    if (f > s->layers.len) vec2_push(&s->layers, (Vec){0});
    vec_push(&s->layers.data[f - 1], val);
}

int freq_stack_pop(FreqStack *s) {
    Vec *highest = &s->layers.data[s->layers.len - 1];
    int val = vec_pop(highest);
    if (highest->len == 0) {
        vec_free(highest);
        s->layers.len--;
    }
    --*map_at(&s->count, val);
    return val;
}

void freq_stack_free(FreqStack *s) {
    map_free(&s->count);
    vec2_free(&s->layers);
    free(s);
}
