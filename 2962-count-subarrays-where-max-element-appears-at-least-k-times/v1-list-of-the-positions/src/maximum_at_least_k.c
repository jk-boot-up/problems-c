#include "maximum_at_least_k.h"

#include "util.h"
#include "vec.h"

long long count_subarrays(const int *nums, int n, int k) {
    int max = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    Vec positions = {0};
    long long total = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] == max) vec_push(&positions, i);
        if (positions.len >= k) total += positions.data[positions.len - k] + 1;
    }
    vec_free(&positions);
    return total;
}
