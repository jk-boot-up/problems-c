#include "merge_stones.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int merge_stones(const int *stones, int n, int k) {
    if ((n - 1) % (k - 1) != 0) return -1;
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix), (*cost)[n] = xcalloc((size_t)n, sizeof *cost);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + stones[i];
    for (int width = k - 1; width < n; width++) {
        for (int i = 0; i + width < n; i++) {
            int j = i + width;
            cost[i][j] = INT_MAX;
            for (int mid = i; mid < j; mid += k - 1) cost[i][j] = imin(cost[i][j], cost[i][mid] + cost[mid + 1][j]);
            if (width % (k - 1) == 0) cost[i][j] += prefix[j + 1] - prefix[i];
        }
    }
    int result = cost[0][n - 1];
    free(prefix);
    free(cost);
    return result;
}
