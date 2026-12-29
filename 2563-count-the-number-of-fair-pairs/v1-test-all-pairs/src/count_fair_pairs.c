#include "count_fair_pairs.h"

long long count_fair_pairs(const int *nums, int n, int lower, int upper) {
    long long pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            long long sum = (long long)nums[i] + nums[j];
            pairs += lower <= sum && sum <= upper;
        }
    }
    return pairs;
}
