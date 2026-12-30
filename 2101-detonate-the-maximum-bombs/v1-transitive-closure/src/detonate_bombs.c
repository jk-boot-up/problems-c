#include "detonate_bombs.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximum_detonation(int (*bombs)[3], int n) {
    bool (*reach)[n] = xmalloc((size_t)n * sizeof *reach); /* reach[i][j]: bomb i also sets off bomb j */
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            long long dx = bombs[i][0] - bombs[j][0], dy = bombs[i][1] - bombs[j][1], r = bombs[i][2];
            reach[i][j] = dx * dx + dy * dy <= r * r;
        }
    }
    for (int m = 0; m < n; m++) {
        for (int i = 0; i < n; i++) {
            if (!reach[i][m]) continue;
            for (int j = 0; j < n; j++) reach[i][j] |= reach[m][j];
        }
    }
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) count += reach[i][j];
        best = imax(best, count);
    }
    free(reach);
    return best;
}
