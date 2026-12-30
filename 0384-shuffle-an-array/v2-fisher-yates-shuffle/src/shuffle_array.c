#include "shuffle_array.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

struct Shuffler {
    int n;
    int original[];
};

Shuffler *shuffler_create(const int *nums, int n) {
    Shuffler *s = xmalloc(sizeof *s + (size_t)n * sizeof *nums);
    s->n = n;
    memcpy(s->original, nums, (size_t)n * sizeof *nums);
    return s;
}

void shuffler_reset(const Shuffler *s, int *out) { memcpy(out, s->original, (size_t)s->n * sizeof *out); }

void shuffler_shuffle(const Shuffler *s, int *out) {
    shuffler_reset(s, out);
    for (int i = s->n - 1; i > 0; i--) swap_int(&out[i], &out[rand() % (i + 1)]);
}

void shuffler_free(Shuffler *s) { free(s); }
