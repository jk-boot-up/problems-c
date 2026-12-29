#include "allocate_mailboxes.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

/* Returns the smallest sum for these n sorted houses, or INT_MAX if there is no mailbox left. */
static int serve(const int *h, int n, int k) {
    if (n == 0) return 0;
    if (k == 0) return INT_MAX;
    int best = INT_MAX;
    for (int size = 1; size <= n; size++) {
        int sum = serve(h + size, n - size, k - 1), median = h[(size - 1) / 2];
        if (sum == INT_MAX) continue;
        for (int i = 0; i < size; i++) sum += abs(h[i] - median);
        best = imin(best, sum);
    }
    return best;
}

int min_distance(const int *houses, int n, int k) {
    int *h = copy_ints(houses, n);
    sort_ints(h, n);
    int sum = serve(h, n, k);
    free(h);
    return sum;
}
