#include "maximum_at_least_k.h"

#include "util.h"

long long count_subarrays(const int *nums, int n, int k) {
    int max = 0, inside = 0, from = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        inside += nums[i] == max;
        while (inside == k) inside -= nums[from++] == max;
        total += from;
    }
    return total;
}
