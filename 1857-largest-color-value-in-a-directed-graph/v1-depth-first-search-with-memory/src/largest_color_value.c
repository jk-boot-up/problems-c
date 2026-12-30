#include "largest_color_value.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef enum { NEW, ON_PATH, FINISHED } State;

/* Computes the counters of node u; returns false if there is a cycle. */
static bool visit(const char *colors, const Vec *next, int (*count)[26], State *state, int u) {
    if (state[u] != NEW) return state[u] == FINISHED;
    state[u] = ON_PATH;
    for (int i = 0; i < next[u].len; i++) {
        int v = next[u].data[i];
        if (!visit(colors, next, count, state, v)) return false;
        for (int c = 0; c < 26; c++) count[u][c] = imax(count[u][c], count[v][c]);
    }
    count[u][colors[u] - 'a']++;
    state[u] = FINISHED;
    return true;
}

int largest_path_value(const char *colors, int (*edges)[2], int m) {
    size_t n = strlen(colors);
    Vec *next = xcalloc(n, sizeof *next);
    for (int i = 0; i < m; i++) vec_push(&next[edges[i][0]], edges[i][1]);
    int (*count)[26] = xcalloc(n, sizeof *count), best = 0; /* largest numbers on paths that start at each node */
    State *state = xcalloc(n, sizeof *state);
    for (size_t u = 0; u < n && best >= 0; u++) {
        bool possible = visit(colors, next, count, state, (int)u);
        for (int c = 0; c < 26; c++) best = possible ? imax(best, count[u][c]) : -1;
    }
    for (size_t u = 0; u < n; u++) vec_free(&next[u]);
    free(next);
    free(count);
    free(state);
    return best;
}
