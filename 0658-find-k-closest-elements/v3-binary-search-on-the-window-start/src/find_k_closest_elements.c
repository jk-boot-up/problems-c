#include "find_k_closest_elements.h"

#include "vec.h"

Vec find_closest_elements(const int *arr, int n, int k, int x) {
    int lo = 0, hi = n - k;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (x - arr[mid] > arr[mid + k] - x) lo = mid + 1; else hi = mid;
    }
    return vec_copy(arr + lo, k);
}
