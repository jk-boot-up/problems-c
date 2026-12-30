#include "scramble_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

typedef struct {
    const char *s1, *s2;
    int n;
    signed char *memo; /* for each start in s1, start in s2 and length: 1 = yes, -1 = no, 0 = not known yet */
} State;

static bool same_letters(const char *a, const char *b, int length) {
    int count[26] = {0};
    for (int i = 0; i < length; i++) {
        count[a[i] - 'a']++;
        count[b[i] - 'a']--;
    }
    for (int c = 0; c < 26; c++) {
        if (count[c] != 0) return false;
    }
    return true;
}

/* Compares the parts of this length that start at i and at j. */
static bool check(const State *t, int i, int j, int length) {
    if (strncmp(t->s1 + i, t->s2 + j, (size_t)length) == 0) return true;
    signed char *known = &t->memo[(i * t->n + j) * (t->n + 1) + length];
    if (*known != 0) return *known > 0;
    bool result = false;
    if (same_letters(t->s1 + i, t->s2 + j, length)) {
        for (int k = 1; k < length && !result; k++) {
            result = (check(t, i, j, k) && check(t, i + k, j + k, length - k)) ||
                     (check(t, i, j + length - k, k) && check(t, i + k, j, length - k));
        }
    }
    *known = result ? 1 : -1;
    return result;
}

bool is_scramble(const char *s1, const char *s2) {
    int n = (int)strlen(s1);
    State state = {s1, s2, n, xcalloc((size_t)(n * n * (n + 1)), 1)};
    bool result = check(&state, 0, 0, n);
    free(state.memo);
    return result;
}
