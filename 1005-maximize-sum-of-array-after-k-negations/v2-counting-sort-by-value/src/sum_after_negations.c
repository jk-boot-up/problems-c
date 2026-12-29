#include "sum_after_negations.h"

#include <stdlib.h>

#include "util.h"

int largest_sum_after_k_negations(const int *nums, int n, int k) {
    int count[201] = {0}, sum = 0, smallest = 100; /* count[x + 100]: how often x occurs */
    for (int i = 0; i < n; i++) {
        count[nums[i] + 100]++;
        sum += nums[i];
        smallest = imin(smallest, abs(nums[i]));
    }
    for (int x = -100; x < 0 && k > 0; x++) {
        int flips = imin(k, count[x + 100]);
        sum -= 2 * x * flips;
        k -= flips;
    }
    return k % 2 == 0 ? sum : sum - 2 * smallest;
}
