#include "frequency_difference.h"

#include <limits.h>

#include "util.h"

/* Returns the largest difference for this pair of digits, or INT_MIN. */
static int difference(const char *s, int k, char a, char b) {
    enum { NONE = INT_MAX / 2 };
    int min[4] = {NONE, NONE, NONE, NONE}, best = INT_MIN; /* min: smallest start by the parity of both counts */
    int end_a = 0, end_b = 0, start_a = 0, start_b = 0;
    for (int end = 1, start = 0; s[end - 1]; end++) {
        end_a += s[end - 1] == a;
        end_b += s[end - 1] == b;
        for (; end - start >= k && end_b > start_b; start++) {
            int parity = start_a % 2 * 2 + start_b % 2;
            min[parity] = imin(min[parity], start_a - start_b);
            start_a += s[start] == a;
            start_b += s[start] == b;
        }
        int fitting = min[(end_a + 1) % 2 * 2 + end_b % 2];
        if (fitting != NONE) best = imax(best, end_a - end_b - fitting);
    }
    return best;
}

int max_difference(const char *s, int k) {
    int best = INT_MIN;
    for (char a = '0'; a <= '4'; a++) {
        for (char b = '0'; b <= '4'; b++) {
            if (a != b) best = imax(best, difference(s, k, a, b));
        }
    }
    return best;
}
