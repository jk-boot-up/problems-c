#include "shortest_path_all_keys.h"

#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

typedef struct {
    char *const *grid;
    int m, n, all, best; /* all: one bit per key */
} State;

static bool can_enter(char cell, int keys) {
    return cell != '#' && (!isupper((unsigned char)cell) || (keys >> (cell - 'A') & 1));
}

static void collect(State *s, int from, int keys, int steps) {
    if (keys == s->all) s->best = imin(s->best, steps);
    if (keys == s->all || steps >= s->best) return;
    int cells = s->m * s->n, n = s->n;
    int *distance = xmalloc((size_t)cells * sizeof *distance), *queue = xmalloc((size_t)cells * sizeof *queue);
    int head = 0, tail = 0;
    for (int i = 0; i < cells; i++) distance[i] = -1;
    distance[from] = 0;
    queue[tail++] = from;
    while (head < tail) {
        int at = queue[head++];
        char here = s->grid[at / n][at % n];
        if (islower((unsigned char)here) && !(keys >> (here - 'a') & 1)) {
            collect(s, at, keys | 1 << (here - 'a'), steps + distance[at]);
            continue; /* passing a new key means collecting it */
        }
        for (int d = 0; d < 4; d++) {
            int r = at / n + DIRS[d][0], c = at % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == s->m || c == n || distance[r * n + c] >= 0 || !can_enter(s->grid[r][c], keys)) continue;
            distance[r * n + c] = distance[at] + 1;
            queue[tail++] = r * n + c;
        }
    }
    free(distance);
    free(queue);
}

int shortest_path_all_keys(char *const *grid, int m) {
    State s = {.grid = grid, .m = m, .n = (int)strlen(grid[0]), .best = INT_MAX};
    int start = 0;
    for (int i = 0; i < m * s.n; i++) {
        char x = grid[i / s.n][i % s.n];
        if (x == '@') start = i;
        if (islower((unsigned char)x)) s.all |= 1 << (x - 'a');
    }
    collect(&s, start, 0, 0);
    return s.best == INT_MAX ? -1 : s.best;
}
