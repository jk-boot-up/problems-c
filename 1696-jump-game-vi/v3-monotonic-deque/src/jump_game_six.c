#include "jump_game_six.h"

#include <stdlib.h>

int max_result(const int *nums, int n, int k) {
    int *score = malloc((size_t)n * sizeof *score), *best = malloc((size_t)n * sizeof *best), head = 0, tail = 0;
    for (int i = 0; i < n; i++) {
        if (head < tail && best[head] < i - k) head++;
        score[i] = nums[i] + (head < tail ? score[best[head]] : 0);
        while (head < tail && score[best[tail - 1]] <= score[i]) tail--;
        best[tail++] = i;
    }
    int result = score[n - 1];
    free(score);
    free(best);
    return result;
}
