#include "matchstick_square.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

/* Places the sticks from index i down to 0. */
static bool place(const int *sticks, int i, int sides[4], int length) {
    if (i < 0) return true; /* the total fits, so all sides are full */
    for (int s = 0; s < 4; s++) {
        bool same_as_before = false;
        for (int p = 0; p < s; p++) same_as_before |= sides[p] == sides[s];
        if (same_as_before || sides[s] + sticks[i] > length) continue;
        sides[s] += sticks[i];
        if (place(sticks, i - 1, sides, length)) return true;
        sides[s] -= sticks[i];
    }
    return false;
}

bool makesquare(const int *matchsticks, int n) {
    int total = 0, sides[4] = {0};
    for (int i = 0; i < n; i++) total += matchsticks[i];
    if (total % 4 != 0) return false;
    int *sorted = copy_ints(matchsticks, n);
    sort_ints(sorted, n);
    bool possible = place(sorted, n - 1, sides, total / 4);
    free(sorted);
    return possible;
}
