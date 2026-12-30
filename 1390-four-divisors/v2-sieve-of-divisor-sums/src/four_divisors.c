#include "four_divisors.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int sum_four_divisors(const int *nums, int n) {
    int max = 0, total = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *count = xcalloc((size_t)max + 1, sizeof *count), *sum = xcalloc((size_t)max + 1, sizeof *sum); /* of the divisors */
    for (int d = 1; d <= max; d++) {
        for (int m = d; m <= max; m += d) {
            count[m]++;
            sum[m] += d;
        }
    }
    for (int i = 0; i < n; i++) total += count[nums[i]] == 4 ? sum[nums[i]] : 0;
    free(count);
    free(sum);
    return total;
}
