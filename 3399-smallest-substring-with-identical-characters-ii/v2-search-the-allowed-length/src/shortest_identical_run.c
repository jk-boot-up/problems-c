#include "shortest_identical_run.h"

#include <string.h>

#include "util.h"

/* Returns how many flips are needed so that no run is longer than length >= 2. */
static int flips(const char *s, int n, int length) {
    int flips = 0;
    for (int i = 1, from = 0; i <= n; i++) {
        if (s[i] == s[from]) continue;
        flips += (i - from) / (length + 1);
        from = i;
    }
    return flips;
}

int min_length(const char *s, int num_ops) {
    int n = (int)strlen(s), odd = 0;
    for (int i = 0; i < n; i++) odd += s[i] - '0' != i % 2;
    if (imin(odd, n - odd) <= num_ops) return 1;
    int lo = 2, hi = n;
    while (lo < hi) {
        int length = lo + (hi - lo) / 2;
        if (flips(s, n, length) <= num_ops) hi = length; else lo = length + 1;
    }
    return lo;
}
