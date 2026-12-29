#include "equal_row_column_pairs.h"

#include <stdlib.h>

#include "hash_map.h"
#include "vec.h"

/* Writes n values, `step` places apart, as text. The caller frees it. */
static char *key_of(const int *values, int n, int step) {
    StrBuf key = {0};
    for (int i = 0; i < n; i++) {
        sb_int(&key, values[i * step]);
        sb_char(&key, ',');
    }
    return sb_take(&key);
}

int equal_pairs(int n, int grid[n][n]) {
    StrMap rows = {0}; /* row -> how often it occurs */
    int pairs = 0;
    for (int r = 0; r < n; r++) {
        char *key = key_of(&grid[r][0], n, 1);
        ++*smap_at(&rows, key);
        free(key);
    }
    for (int c = 0; c < n; c++) {
        char *key = key_of(&grid[0][c], n, n);
        pairs += (int)smap_get(&rows, key, 0);
        free(key);
    }
    smap_free(&rows);
    return pairs;
}
