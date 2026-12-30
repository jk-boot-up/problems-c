#include "find_the_town_judge.h"

#include <stdlib.h>

#include "alloc.h"

int find_judge(int n, int (*trust)[2], int count) {
    int *score = xcalloc((size_t)n + 1, sizeof *score), result = -1;
    for (int i = 0; i < count; i++) {
        score[trust[i][0]]--;
        score[trust[i][1]]++;
    }
    for (int p = 1; p <= n; p++) {
        if (score[p] == n - 1) result = p;
    }
    free(score);
    return result;
}
