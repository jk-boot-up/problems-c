#include "frog_jump.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

bool can_cross(const int *stones, int n) {
    HashMap index = {0};
    for (int i = 0; i < n; i++) map_put(&index, stones[i], i);
    bool (*lands)[n + 1] = xcalloc((size_t)n, sizeof *lands); /* lands[i][k]: a jump of length k can end on stone i */
    lands[0][0] = true;
    for (int i = 0; i < n; i++) {
        for (int k = 0; k <= i; k++) {
            if (!lands[i][k]) continue;
            for (int next = imax(1, k - 1); next <= k + 1; next++) {
                const long long *j = map_find(&index, stones[i] + next);
                if (j) lands[*j][next] = true;
            }
        }
    }
    bool result = false;
    for (int k = 0; k <= n; k++) result |= lands[n - 1][k];
    map_free(&index);
    free(lands);
    return result;
}
