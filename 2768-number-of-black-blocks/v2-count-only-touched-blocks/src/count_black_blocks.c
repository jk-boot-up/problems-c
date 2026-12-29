#include "count_black_blocks.h"

#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"

void count_black_blocks(int m, int n, int (*cells)[2], int count, long long blocks[5]) {
    HashMap black = {0}; /* top left corner of a block -> black cells in it */
    for (int i = 0; i < count; i++) {
        for (int x = imax(0, cells[i][0] - 1); x <= imin(cells[i][0], m - 2); x++) {
            for (int y = imax(0, cells[i][1] - 1); y <= imin(cells[i][1], n - 2); y++) ++*map_at(&black, (long long)x * n + y);
        }
    }
    memset(blocks, 0, 5 * sizeof *blocks);
    blocks[0] = (m - 1LL) * (n - 1) - black.size;
    for (MapEntry *e = NULL; (e = map_next(&black, e));) blocks[e->value]++;
    map_free(&black);
}
