#include "wiggle_sort_two.h"

#include <stdlib.h>

#include "util.h"

void wiggle_sort(int *nums, int n) {
    int *sorted = copy_ints(nums, n), low = (n - 1) / 2, high = n - 1; /* the largest of both halves */
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) nums[i] = i % 2 == 0 ? sorted[low--] : sorted[high--];
    free(sorted);
}
