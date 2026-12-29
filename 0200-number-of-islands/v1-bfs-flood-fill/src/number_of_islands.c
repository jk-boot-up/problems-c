#include "number_of_islands.h"

#include "vec.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int num_islands(int m, int n, char grid[m][n + 1]) {
    int islands = 0;
    for (int start = 0; start < m * n; start++) {
        if (grid[start / n][start % n] != '1') continue;
        islands++;
        Vec frontier = {0}; /* cell (r, c) is stored as r * n + c */
        vec_push(&frontier, start);
        grid[start / n][start % n] = '0';
        while (frontier.len > 0) {
            Vec next = {0};
            for (int i = 0; i < frontier.len; i++) {
                for (int d = 0; d < 4; d++) {
                    int r = frontier.data[i] / n + DIRS[d][0], c = frontier.data[i] % n + DIRS[d][1];
                    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != '1') continue;
                    grid[r][c] = '0';
                    vec_push(&next, r * n + c);
                }
            }
            vec_free(&frontier);
            frontier = next;
        }
        vec_free(&frontier);
    }
    return islands;
}
