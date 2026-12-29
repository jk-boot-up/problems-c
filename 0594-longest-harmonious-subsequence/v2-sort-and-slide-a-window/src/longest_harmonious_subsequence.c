#include "longest_harmonious_subsequence.h"

#include <stdlib.h>

#include "util.h"

int find_lhs(const int *nums, int n) {
    int *a = copy_ints(nums, n), best = 0;
    sort_ints(a, n);
    for (int left = 0, right = 0; right < n; right++) {
        while ((long long)a[right] - a[left] > 1) left++;
        if (a[right] - a[left] == 1) best = imax(best, right - left + 1);
    }
    free(a);
    return best;
}
