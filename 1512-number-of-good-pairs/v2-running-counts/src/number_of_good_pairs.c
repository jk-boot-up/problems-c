#include "number_of_good_pairs.h"

int num_identical_pairs(const int *nums, int n) {
    int seen[101] = {0}, pairs = 0;
    for (int i = 0; i < n; i++) pairs += seen[nums[i]]++; /* one pair with each equal number before */
    return pairs;
}
