#include "dice_rolls_target_sum.h"

#include <stdlib.h>

#include "alloc.h"

#define MOD 1000000007

int num_rolls_to_target(int n, int k, int target) {
    int *ways = xcalloc((size_t)target + 1, sizeof *ways); /* ways[s] for the dice so far */
    ways[0] = 1;
    for (int d = 1; d <= n; d++) {
        int *next = xcalloc((size_t)target + 1, sizeof *next);
        for (int s = 1; s <= target; s++) {
            for (int face = 1; face <= k && face <= s; face++) next[s] = (next[s] + ways[s - face]) % MOD;
        }
        free(ways);
        ways = next;
    }
    int result = ways[target];
    free(ways);
    return result;
}
