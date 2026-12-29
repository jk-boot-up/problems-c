#include "closest_equal_element.h"

void solve_queries(const int *nums, int n, const int *queries, int q, int *out) {
    for (int k = 0; k < q; k++) {
        int i = queries[k], d = 1;
        while (2 * d <= n && nums[(i + d) % n] != nums[i] && nums[(i - d + n) % n] != nums[i]) d++;
        out[k] = 2 * d <= n ? d : -1;
    }
}
