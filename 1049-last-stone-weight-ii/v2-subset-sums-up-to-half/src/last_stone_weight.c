#include "last_stone_weight.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int last_stone_weight_ii(const int *stones, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += stones[i];
    int half = total / 2;
    bool *reachable = xcalloc((size_t)half + 1, sizeof *reachable); /* sums of some stones */
    reachable[0] = true;
    for (int i = 0; i < n; i++) {
        for (int sum = half; sum >= stones[i]; sum--) reachable[sum] |= reachable[sum - stones[i]];
    }
    while (!reachable[half]) half--;
    free(reachable);
    return total - 2 * half;
}
