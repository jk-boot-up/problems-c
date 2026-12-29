#include "make_complementary.h"

#include "util.h"

int min_moves(const int *nums, int n, int limit) {
    int best = n;
    for (int target = 2; target <= 2 * limit; target++) {
        int moves = 0;
        for (int i = 0; i < n / 2; i++) {
            int a = nums[i], b = nums[n - 1 - i];
            if (a + b == target) continue;
            moves += target > imin(a, b) && target <= imax(a, b) + limit ? 1 : 2;
        }
        best = imin(best, moves);
    }
    return best;
}
