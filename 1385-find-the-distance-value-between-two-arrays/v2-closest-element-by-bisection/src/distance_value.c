#include "distance_value.h"

#include <stdlib.h>

#include "util.h"

int find_the_distance_value(const int *arr1, int m, const int *arr2, int n, int d) {
    int *sorted = copy_ints(arr2, n), count = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < m; i++) {
        int lo = 0, hi = n;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (sorted[mid] >= arr1[i] - d) hi = mid; else lo = mid + 1;
        }
        count += lo == n || sorted[lo] > arr1[i] + d;
    }
    free(sorted);
    return count;
}
