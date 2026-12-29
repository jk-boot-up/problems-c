#include "magic_squares.h"

#include <string.h>

static const char CYCLE[] = "8167294381672943", BACKWARDS[] = "3492761834927618";
static const int RING[8][2] = {{0, 0}, {0, 1}, {0, 2}, {1, 2}, {2, 2}, {2, 1}, {2, 0}, {1, 0}};

int num_magic_squares_inside(int m, int n, int grid[m][n]) {
    int count = 0;
    for (int r = 0; r + 2 < m; r++) {
        for (int c = 0; c + 2 < n; c++) {
            if (grid[r + 1][c + 1] != 5 || grid[r][c] % 2 == 1) continue;
            char ring[9] = "";
            for (int i = 0; i < 8; i++) ring[i] = (char)('0' + grid[r + RING[i][0]][c + RING[i][1]]);
            count += strstr(CYCLE, ring) || strstr(BACKWARDS, ring);
        }
    }
    return count;
}
