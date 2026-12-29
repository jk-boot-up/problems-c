#include "largest_digit_sum_groups.h"

#include <stdio.h>
#include <string.h>

#include "util.h"

enum { SUMS = 9 * 5 + 1 }; /* possible digit sums of numbers with up to five digits */

int count_largest_group(int n) {
    int smaller[SUMS] = {0}, own = 0; /* prefixes below the one of n by digit sum; digit sum of the prefix of n */
    char digits[12];
    snprintf(digits, sizeof digits, "%d", n);
    for (const char *c = digits; *c; c++) {
        int next[SUMS] = {0};
        for (int s = 0; s < SUMS; s++) {
            for (int d = 0; d < 10 && smaller[s] > 0; d++) next[s + d] += smaller[s];
        }
        for (int d = 0; d < *c - '0'; d++) next[own + d]++;
        own += *c - '0';
        memcpy(smaller, next, sizeof next);
    }
    smaller[own]++; /* n itself */
    smaller[0]--;   /* the number 0 */
    int max = 0, groups = 0;
    for (int s = 0; s < SUMS; s++) max = imax(max, smaller[s]);
    for (int s = 0; s < SUMS; s++) groups += smaller[s] == max;
    return groups;
}
