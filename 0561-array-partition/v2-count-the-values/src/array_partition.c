#include "array_partition.h"

#include <stdbool.h>

enum { LIMIT = 10000 };

int array_pair_sum(const int *nums, int n) {
    int count[2 * LIMIT + 1] = {0}, sum = 0;
    for (int i = 0; i < n; i++) count[nums[i] + LIMIT]++;
    bool first = true; /* the next number is the smaller one of its pair */
    for (int i = 0; i <= 2 * LIMIT; i++) {
        for (int k = count[i]; k > 0; k--) {
            if (first) sum += i - LIMIT;
            first = !first;
        }
    }
    return sum;
}
