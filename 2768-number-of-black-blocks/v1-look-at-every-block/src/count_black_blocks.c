#include "count_black_blocks.h"

#include <string.h>

#include "hash_map.h"

void count_black_blocks(int m, int n, int (*cells)[2], int count, long long blocks[5]) {
    HashMap black = {0};
    for (int i = 0; i < count; i++) map_add(&black, (long long)cells[i][0] * n + cells[i][1]);
    memset(blocks, 0, 5 * sizeof *blocks);
    for (int x = 0; x < m - 1; x++) {
        for (int y = 0; y < n - 1; y++) {
            int in_block = 0;
            for (int k = 0; k < 4; k++) in_block += map_has(&black, (long long)(x + k / 2) * n + y + k % 2);
            blocks[in_block]++;
        }
    }
    map_free(&black);
}
