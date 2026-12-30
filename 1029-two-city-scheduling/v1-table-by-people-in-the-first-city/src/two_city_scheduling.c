#include "two_city_scheduling.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int two_city_sched_cost(int (*costs)[2], int n) {
    int half = n / 2;
    int *best = xmalloc((size_t)(half + 1) * sizeof *best); /* best[a]: lowest total with a people in A so far */
    best[0] = 0;
    for (int a = 1; a <= half; a++) best[a] = INT_MAX / 2; /* not possible yet */
    for (int i = 0; i < n; i++) {
        for (int a = imin(half, i + 1); a >= 0; a--) {
            int to_b = i - a < half ? best[a] + costs[i][1] : INT_MAX / 2;
            int to_a = a > 0 ? best[a - 1] + costs[i][0] : INT_MAX / 2;
            best[a] = imin(INT_MAX / 2, imin(to_a, to_b));
        }
    }
    int result = best[half];
    free(best);
    return result;
}
