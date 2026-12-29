#include "happy_number.h"

#include <stdbool.h>

#include "hash_map.h"

static int next(int x) {
    int sum = 0;
    for (; x > 0; x /= 10) {
        int d = x % 10;
        sum += d * d;
    }
    return sum;
}

bool is_happy(int n) {
    HashMap seen = {0}; /* used as a set */
    while (n != 1 && map_add(&seen, n)) {
        n = next(n);
    }
    map_free(&seen);
    return n == 1;
}
