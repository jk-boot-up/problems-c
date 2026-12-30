#include "longest_string_chain.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int cmp_length(const void *a, const void *b) {
    size_t x = strlen(*(char *const *)a), y = strlen(*(char *const *)b);
    return (x > y) - (x < y);
}

/* Returns whether b is a with one more letter. */
static bool precedes(const char *a, const char *b) {
    if (strlen(a) + 1 != strlen(b)) return false;
    for (; *a && *b; b++) a += *a == *b;
    return !*a;
}

int longest_str_chain(char *const *words, int n) {
    char **w = xmalloc((size_t)n * sizeof *w);
    int *dp = xcalloc((size_t)n, sizeof *dp), best = 0;
    memcpy(w, words, (size_t)n * sizeof *w);
    qsort(w, (size_t)n, sizeof *w, cmp_length);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] > dp[i] && precedes(w[j], w[i])) dp[i] = dp[j];
        }
        best = imax(best, ++dp[i]);
    }
    free(w);
    free(dp);
    return best;
}
