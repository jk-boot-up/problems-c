#include "word_search.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "alloc.h"

typedef struct {
    int cell;           /* r * n + c */
    uint64_t visited;   /* one bit per cell */
} Path;

static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

bool exist(int m, int n, char board[m][n + 1], const char *word) {
    int size = 0;
    Path *paths = xmalloc((size_t)(m * n) * sizeof *paths);
    for (int i = 0; i < m * n; i++) {
        if (board[i / n][i % n] == word[0]) paths[size++] = (Path){i, (uint64_t)1 << i};
    }
    for (int k = 1; word[k] && size > 0; k++) {
        Path *longer = xmalloc((size_t)(4 * size) * sizeof *longer);
        int count = 0;
        for (int i = 0; i < size; i++) {
            for (int d = 0; d < 4; d++) {
                int r = paths[i].cell / n + DIRS[d][0], c = paths[i].cell % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == m || c == n || board[r][c] != word[k]) continue;
                uint64_t bit = (uint64_t)1 << (r * n + c);
                if (!(paths[i].visited & bit)) longer[count++] = (Path){r * n + c, paths[i].visited | bit};
            }
        }
        free(paths);
        paths = longer;
        size = count;
    }
    free(paths);
    return size > 0;
}
