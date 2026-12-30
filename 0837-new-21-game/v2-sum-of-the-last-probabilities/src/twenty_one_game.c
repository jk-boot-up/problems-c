#include "twenty_one_game.h"

#include <stdlib.h>

#include "alloc.h"

double new_21_game(int n, int k, int max_pts) {
    if (k == 0) return 1;
    double *reach = xmalloc(((size_t)n + 1) * sizeof *reach), window = 1, result = 0;
    reach[0] = 1;
    for (int i = 1; i <= n; i++) {
        reach[i] = window / max_pts;
        if (i < k) window += reach[i];
        else result += reach[i];
        if (i >= max_pts && i - max_pts < k) window -= reach[i - max_pts];
    }
    free(reach);
    return result;
}
