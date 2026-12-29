#include "last_stone_weight.h"

#include <stdlib.h>

#include "util.h"

static int smallest(const int *stones, int n, int difference) {
    if (n == 0) return difference;
    return imin(smallest(stones + 1, n - 1, difference + stones[0]), smallest(stones + 1, n - 1, abs(difference - stones[0])));
}

int last_stone_weight_ii(const int *stones, int n) { return smallest(stones, n, 0); }
