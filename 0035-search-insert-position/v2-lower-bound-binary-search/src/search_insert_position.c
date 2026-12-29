#include "search_insert_position.h"

int search_insert(const int *nums, int n, int target) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < target) lo = mid + 1; else hi = mid;
    }
    return lo;
}
