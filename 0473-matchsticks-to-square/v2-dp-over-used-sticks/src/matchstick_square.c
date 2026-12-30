#include "matchstick_square.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool makesquare(const int *matchsticks, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += matchsticks[i];
    if (total % 4 != 0) return false;
    int side = total / 4, size = 1 << n;
    int *filled = xmalloc((size_t)size * sizeof *filled); /* length of the side in work for each set of sticks, or -1 */
    for (int mask = 0; mask < size; mask++) filled[mask] = -1;
    filled[0] = 0;
    for (int mask = 0; mask < size; mask++) {
        if (filled[mask] < 0) continue;
        for (int i = 0; i < n; i++) {
            if ((mask >> i & 1) == 1 || filled[mask] + matchsticks[i] > side) continue;
            filled[mask | 1 << i] = (filled[mask] + matchsticks[i]) % side;
        }
    }
    bool possible = filled[size - 1] == 0;
    free(filled);
    return possible;
}
