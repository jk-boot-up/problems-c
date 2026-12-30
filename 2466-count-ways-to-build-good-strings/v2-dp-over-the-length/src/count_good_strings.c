#include "count_good_strings.h"

#include <stdlib.h>

#include "alloc.h"

#define MOD 1000000007

int count_good_strings(int low, int high, int zero, int one) {
    int *ways = xcalloc((size_t)high + 1, sizeof *ways), total = 0; /* texts per length */
    ways[0] = 1;
    for (int length = 1; length <= high; length++) {
        if (length >= zero) ways[length] += ways[length - zero];
        if (length >= one) ways[length] = (ways[length] + ways[length - one]) % MOD;
        if (length >= low) total = (total + ways[length]) % MOD;
    }
    free(ways);
    return total;
}
