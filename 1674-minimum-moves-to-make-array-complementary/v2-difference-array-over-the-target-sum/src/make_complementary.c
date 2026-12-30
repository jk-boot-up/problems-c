#include "make_complementary.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_moves(const int *nums, int n, int limit) {
    int *change = xcalloc(2 * (size_t)limit + 2, sizeof *change);
    for (int i = 0; i < n / 2; i++) {
        int a = imin(nums[i], nums[n - 1 - i]), b = imax(nums[i], nums[n - 1 - i]);
        change[a + 1]--;         /* from 2 moves to 1 */
        change[a + b]--;         /* to 0 */
        change[a + b + 1]++;     /* back to 1 */
        change[b + limit + 1]++; /* back to 2 */
    }
    int moves = n, best = n;
    for (int target = 2; target <= 2 * limit; target++) {
        moves += change[target];
        best = imin(best, moves);
    }
    free(change);
    return best;
}
