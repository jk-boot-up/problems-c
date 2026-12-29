#include "total_cost_to_hire.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

long long total_cost(const int *costs, int n, int k, int candidates) {
    int *workers = copy_ints(costs, n);
    long long total = 0;
    for (; k > 0; k--, n--) {
        int best = 0;
        for (int i = 1; i < n; i++) {
            bool candidate = i < candidates || i >= n - candidates;
            if (candidate && workers[i] < workers[best]) best = i;
        }
        total += workers[best];
        memmove(workers + best, workers + best + 1, (size_t)(n - best - 1) * sizeof *workers);
    }
    free(workers);
    return total;
}
