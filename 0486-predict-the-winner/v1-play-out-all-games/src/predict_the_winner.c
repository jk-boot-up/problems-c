#include "predict_the_winner.h"

#include <stdbool.h>

#include "util.h"

/* Returns by how much the player whose turn it is can win with these n numbers. */
static int lead(const int *nums, int n) {
    if (n == 1) return nums[0];
    return imax(nums[0] - lead(nums + 1, n - 1), nums[n - 1] - lead(nums, n - 1));
}

bool predict_the_winner(const int *nums, int n) {
    return lead(nums, n) >= 0;
}
