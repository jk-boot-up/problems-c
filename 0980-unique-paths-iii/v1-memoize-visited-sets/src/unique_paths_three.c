#include "unique_paths_three.h"

#include "hash_map.h"

static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

typedef struct {
    int m, n, all, end; /* all: one bit for each cell without an obstacle */
    HashMap memo;
} State;

static int ways(State *s, int cell, int seen) {
    if (cell == s->end) return seen == s->all;
    int key = seen << 5 | cell, sum = 0;
    const long long *known = map_find(&s->memo, key);
    if (known) return (int)*known;
    for (int d = 0; d < 4; d++) {
        int r = cell / s->n + DIRS[d][0], c = cell % s->n + DIRS[d][1];
        if (r < 0 || c < 0 || r == s->m || c == s->n) continue;
        int next = 1 << (r * s->n + c);
        if ((s->all & next) && !(seen & next)) sum += ways(s, r * s->n + c, seen | next);
    }
    map_put(&s->memo, key, sum);
    return sum;
}

int unique_paths_iii(int m, int n, int grid[m][n]) {
    State s = {.m = m, .n = n};
    int start = 0;
    for (int i = 0; i < m * n; i++) {
        int x = grid[i / n][i % n];
        if (x >= 0) s.all |= 1 << i;
        if (x == 1) start = i;
        if (x == 2) s.end = i;
    }
    int result = ways(&s, start, 1 << start);
    map_free(&s.memo);
    return result;
}
