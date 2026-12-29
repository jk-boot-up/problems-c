#include "count_negatives.h"

int count_negatives(int m, int n, int grid[m][n]) {
    int count = 0;
    for (int r = 0; r < m; r++) {
        int lo = 0, hi = n; /* search the first negative number */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (grid[r][mid] < 0) hi = mid; else lo = mid + 1;
        }
        count += n - lo;
    }
    return count;
}
