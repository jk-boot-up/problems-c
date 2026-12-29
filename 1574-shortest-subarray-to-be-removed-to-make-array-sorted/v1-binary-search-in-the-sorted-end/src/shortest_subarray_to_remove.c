#include "shortest_subarray_to_remove.h"

#include "util.h"

int find_length_of_shortest_subarray(const int *arr, int n) {
    int start = n - 1; /* the sorted end begins here */
    while (start > 0 && arr[start - 1] <= arr[start]) start--;
    int best = start;
    for (int left = 0; left < start && (left == 0 || arr[left - 1] <= arr[left]); left++) {
        int lo = start, hi = n; /* search the first number of the end that is not smaller than arr[left] */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (arr[mid] >= arr[left]) hi = mid; else lo = mid + 1;
        }
        best = imin(best, lo - left - 1);
    }
    return best;
}
