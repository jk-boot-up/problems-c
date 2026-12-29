#include "longest_consecutive_sequence.h"

#include <stdlib.h>

#include "util.h"

int longest_consecutive(const int *nums, int n) {
    if (n == 0) return 0;
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int best = 1, run = 1;
    for (int i = 1; i < n; i++) {
        if (a[i] == a[i - 1]) continue;
        run = a[i] - 1 == a[i - 1] ? run + 1 : 1;
        best = imax(best, run);
    }
    free(a);
    return best;
}
