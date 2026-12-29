//// h
/* The count cells {x, y} of an m x n grid are black. Writes to blocks[i] how many of the 2 x 2 blocks have i black cells. */
void count_black_blocks(int m, int n, int (*cells)[2], int count, long long blocks[5]);
//// v1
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
//// v2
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
//// test
static void check(const int *expected, int m, int n, int (*cells)[2], int count) {
    long long blocks[5];
    count_black_blocks(m, n, cells, count, blocks);
    for (int i = 0; i < 5; i++) CHECK_INT(expected[i], blocks[i]);
}

TEST(examples) {
    check((int[]){3, 1, 0, 0, 0}, 3, 3, ROWS(2, {0, 0}));
    check((int[]){0, 2, 2, 0, 0}, 3, 3, ROWS(2, {0, 0}, {1, 1}, {0, 2}));
    check((int[]){0, 0, 0, 0, 1}, 2, 2, ROWS(2, {0, 0}, {1, 1}, {0, 1}, {1, 0}));
    check((int[]){12, 0, 0, 0, 0}, 4, 5, NULL, 0);
}
