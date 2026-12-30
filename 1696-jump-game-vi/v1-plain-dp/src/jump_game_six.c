#include "jump_game_six.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_result(const int *nums, int n, int k) {
    int *score = xmalloc((size_t)n * sizeof *score);
    score[0] = nums[0];
    for (int i = 1; i < n; i++) {
        int best = INT_MIN;
        for (int j = imax(0, i - k); j < i; j++) best = imax(best, score[j]);
        score[i] = nums[i] + best;
    }
    int result = score[n - 1];
    free(score);
    return result;
}
