#include "largest_digit_sum_groups.h"

#include "util.h"

enum { SUMS = 9 * 5 + 1 }; /* possible digit sums of numbers with up to five digits */

int count_largest_group(int n) {
    int size[SUMS] = {0}, max = 0, groups = 0;
    for (int i = 1; i <= n; i++) {
        int sum = 0;
        for (int x = i; x > 0; x /= 10) sum += x % 10;
        max = imax(max, ++size[sum]);
    }
    for (int s = 0; s < SUMS; s++) groups += size[s] == max;
    return groups;
}
