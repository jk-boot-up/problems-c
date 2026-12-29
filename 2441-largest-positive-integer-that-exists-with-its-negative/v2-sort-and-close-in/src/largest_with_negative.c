#include "largest_with_negative.h"

#include <stdlib.h>

#include "util.h"

int find_max_k(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), left = 0, right = n - 1;
    sort_ints(sorted, n);
    while (left < right && sorted[left] + sorted[right] != 0) {
        if (sorted[left] + sorted[right] < 0) left++; else right--;
    }
    int result = left < right ? sorted[right] : -1;
    free(sorted);
    return result;
}
