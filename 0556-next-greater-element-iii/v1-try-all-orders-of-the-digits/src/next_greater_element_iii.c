#include "next_greater_element_iii.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

/* Puts the digits of rest behind number in all orders and keeps the smallest result above n in best. */
static void build(const char *rest, long long number, int n, long long *best) {
    if (!*rest) {
        if (number > n) *best = lmin(*best, number);
        return;
    }
    for (int i = 0; rest[i]; i++) {
        if (strchr(rest, rest[i]) != rest + i) continue; /* the same digit was tried here already */
        char others[12];
        memcpy(others, rest, (size_t)i);
        strcpy(others + i, rest + i + 1);
        build(others, 10 * number + rest[i] - '0', n, best);
    }
}

int next_greater_element(int n) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", n);
    long long best = LLONG_MAX;
    build(digits, 0, n, &best);
    return best > INT_MAX ? -1 : (int)best;
}
