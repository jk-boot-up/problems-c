#include "symmetric_integers.h"

#include "util.h"

static int digit_sum(int half) { return half / 10 + half % 10; }

/* Returns the number of symmetric integers up to x. */
static int up_to(int x) {
    int total = imin(x, 99) / 11, left = x / 100;
    for (int half = 10; half < imin(left, 100); half++) {
        int s = digit_sum(half);
        total += s <= 9 ? s + 1 : 19 - s;
    }
    if (left < 10 || left >= 100) return total;
    for (int right = 0; right <= x % 100; right++) total += digit_sum(right) == digit_sum(left);
    return total;
}

int count_symmetric_integers(int low, int high) { return up_to(high) - up_to(low - 1); }
