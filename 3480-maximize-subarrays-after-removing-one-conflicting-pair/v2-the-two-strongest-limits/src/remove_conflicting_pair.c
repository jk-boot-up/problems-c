#include "remove_conflicting_pair.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

long long max_subarrays(int n, int (*conflicting_pairs)[2], int p) {
    Vec *partners = xcalloc((size_t)n + 1, sizeof *partners); /* the smaller numbers by the larger one of each pair */
    long long *gain = xcalloc((size_t)n + 1, sizeof *gain), total = 0, best_gain = 0;
    for (int i = 0; i < p; i++) {
        int a = conflicting_pairs[i][0], b = conflicting_pairs[i][1];
        vec_push(&partners[imax(a, b)], imin(a, b));
    }
    int first = 0, second = 0;
    for (int r = 1; r <= n; r++) {
        for (int i = 0; i < partners[r].len; i++) {
            int a = partners[r].data[i];
            if (a > first) {
                second = first;
                first = a;
            } else {
                second = imax(second, a);
            }
        }
        total += r - first;
        gain[first] += first - second;
        best_gain = lmax(best_gain, gain[first]);
    }
    for (int i = 0; i <= n; i++) vec_free(&partners[i]);
    free(partners);
    free(gain);
    return total + best_gain;
}
