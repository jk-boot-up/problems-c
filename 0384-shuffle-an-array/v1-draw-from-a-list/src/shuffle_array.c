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
    int *rest = copy_ints(s->original, s->n);
    for (int left = s->n; left > 0; left--) {
        int i = rand() % left;
        *out++ = rest[i];
        memmove(rest + i, rest + i + 1, (size_t)(left - 1 - i) * sizeof *rest);
    }
    free(rest);
}

void shuffler_free(Shuffler *s) { free(s); }
