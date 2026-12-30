//// h
/* The numbers are heights of blocks. Returns how much water stays on the map after rain; it runs off over the border. */
int trap_rain_water(int m, int n, int height_map[m][n]);
//// v1
int trap_rain_water(int m, int n, int height_map[m][n]) {
    int (*level)[n] = xmalloc((size_t)m * sizeof *level), water = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            bool border = r == 0 || c == 0 || r == m - 1 || c == n - 1;
            level[r][c] = border ? height_map[r][c] : INT_MAX;
        }
    }
    for (bool changed = true; changed;) {
        changed = false;
        for (int r = 1; r < m - 1; r++) {
            for (int c = 1; c < n - 1; c++) {
                int low = imin(imin(level[r - 1][c], level[r + 1][c]), imin(level[r][c - 1], level[r][c + 1]));
                int next = imax(height_map[r][c], low);
                if (next >= level[r][c]) continue;
                level[r][c] = next;
                changed = true;
            }
        }
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) water += level[r][c] - height_map[r][c];
    }
    free(level);
    return water;
}
//// v2
static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

int trap_rain_water(int m, int n, int height_map[m][n]) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int water = 0;
    Heap wall = {0}; /* level and cell r * n + c */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (r > 0 && c > 0 && r < m - 1 && c < n - 1) continue;
            seen[r * n + c] = true;
            heap_push(&wall, height_map[r][c], 0, r * n + c);
        }
    }
    while (wall.len > 0) {
        HeapItem lowest = heap_pop(&wall);
        int level = (int)lowest.key, cell = (int)lowest.value;
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            water += imax(0, level - height_map[r][c]);
            heap_push(&wall, imax(level, height_map[r][c]), 0, r * n + c);
        }
    }
    free(seen);
    heap_free(&wall);
    return water;
}
//// test
TEST(examples) {
    CHECK_INT(4, trap_rain_water(GRID(6, {1, 4, 3, 1, 3, 2}, {3, 2, 1, 3, 2, 4}, {2, 3, 3, 2, 3, 1})));
    CHECK_INT(10, trap_rain_water(GRID(5, {3, 3, 3, 3, 3}, {3, 2, 2, 2, 3}, {3, 2, 1, 2, 3}, {3, 2, 2, 2, 3}, {3, 3, 3, 3, 3})));
    CHECK_INT(0, trap_rain_water(GRID(2, {1, 2}, {3, 4})));
    CHECK_INT(14, trap_rain_water(GRID(4, {12, 13, 1, 12}, {13, 4, 13, 12}, {13, 8, 10, 12}, {12, 13, 12, 12}, {13, 13, 13, 13})));
}
