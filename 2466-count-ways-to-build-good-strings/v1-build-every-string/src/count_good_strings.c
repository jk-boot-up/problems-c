#include "count_good_strings.h"

static long long count(int length, int low, int high, int zero, int one) {
    if (length > high) return 0;
    return (length >= low) + count(length + zero, low, high, zero, one) + count(length + one, low, high, zero, one);
}

int count_good_strings(int low, int high, int zero, int one) {
    return (int)(count(0, low, high, zero, one) % 1000000007);
}
