#include "detonate_bombs.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static bool reaches(const int *a, const int *b) {
    long long dx = a[0] - b[0], dy = a[1] - b[1], r = a[2];
    return dx * dx + dy * dy <= r * r;
}

/* Sets off bomb i and returns how many more bombs are gone, itself included. */
static int detonate(int (*bombs)[3], int n, int i, bool *gone) {
    int count = 1;
    gone[i] = true;
    for (int j = 0; j < n; j++) {
        if (!gone[j] && reaches(bombs[i], bombs[j])) count += detonate(bombs, n, j, gone);
    }
    return count;
}

int maximum_detonation(int (*bombs)[3], int n) {
    bool *gone = xmalloc((size_t)n * sizeof *gone);
    int best = 0;
    for (int i = 0; i < n; i++) {
        memset(gone, 0, (size_t)n * sizeof *gone);
        best = imax(best, detonate(bombs, n, i, gone));
    }
    free(gone);
    return best;
}
