#include "ones_and_zeroes.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int (*weight)[2]; /* zeros and ones of each string */
    int *memo;        /* result + 1, or 0 if it is not known yet */
    int count, m, n;
} State;

static int best(State *s, int i, int zeros, int ones) {
    if (i == s->count) return 0;
    int *memo = &s->memo[(i * (s->m + 1) + zeros) * (s->n + 1) + ones];
    if (*memo > 0) return *memo - 1;
    int result = best(s, i + 1, zeros, ones);
    int left0 = zeros - s->weight[i][0], left1 = ones - s->weight[i][1];
    if (left0 >= 0 && left1 >= 0) result = imax(result, 1 + best(s, i + 1, left0, left1));
    *memo = result + 1;
    return result;
}

int find_max_form(char *const *strs, int count, int m, int n) {
    State s = {.count = count, .m = m, .n = n};
    s.weight = xcalloc((size_t)count, sizeof *s.weight);
    s.memo = xcalloc((size_t)(count * (m + 1) * (n + 1)), sizeof *s.memo);
    for (int i = 0; i < count; i++) {
        for (const char *c = strs[i]; *c; c++) s.weight[i][*c - '0']++;
    }
    int result = best(&s, 0, m, n);
    free(s.weight);
    free(s.memo);
    return result;
}
