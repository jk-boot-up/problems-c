#include "max_team_performance.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_performance(int n, const int *speed, const int *efficiency, int k) {
    int *speeds = xmalloc((size_t)n * sizeof *speeds);
    long long best = 0;
    for (int i = 0; i < n; i++) {
        int size = 0;
        for (int j = 0; j < n; j++) {
            if (efficiency[j] >= efficiency[i]) speeds[size++] = speed[j];
        }
        sort_ints(speeds, size);
        long long sum = 0;
        for (int j = imax(0, size - k); j < size; j++) sum += speeds[j];
        best = lmax(best, sum * efficiency[i]);
    }
    free(speeds);
    return (int)(best % 1000000007);
}
