#include "sum_of_averages.h"

#include <stdlib.h>

#include "alloc.h"

double largest_sum_of_averages(const int *nums, int n, int k) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix);
    double *best = xcalloc((size_t)n + 1, sizeof *best); /* for the first numbers with the parts so far */
    for (int i = 1; i <= n; i++) {
        prefix[i] = prefix[i - 1] + nums[i - 1];
        best[i] = (double)prefix[i] / i;
    }
    for (int parts = 2; parts <= k; parts++) {
        for (int i = n; i >= parts; i--) {
            for (int j = parts - 1; j < i; j++) {
                double all = best[j] + (double)(prefix[i] - prefix[j]) / (i - j);
                if (all > best[i]) best[i] = all;
            }
        }
    }
    double result = best[n];
    free(prefix);
    free(best);
    return result;
}
