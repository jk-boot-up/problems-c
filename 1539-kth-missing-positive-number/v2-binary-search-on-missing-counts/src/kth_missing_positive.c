#include "kth_missing_positive.h"

int find_kth_positive(const int *arr, int n, int k) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2, missing = arr[mid] - mid - 1; /* numbers missing before arr[mid] */
        if (missing < k) lo = mid + 1; else hi = mid;
    }
    return lo + k;
}
