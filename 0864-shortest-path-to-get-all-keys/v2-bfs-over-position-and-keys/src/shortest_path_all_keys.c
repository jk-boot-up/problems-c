#include "shortest_path_all_keys.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int shortest_path_all_keys(char *const *grid, int m) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    int n = (int)strlen(grid[0]), all = 0, start = 0;
    for (int i = 0; i < m * n; i++) {
        char x = grid[i / n][i % n];
        if (x == '@') start = i;
        if (islower((unsigned char)x)) all |= 1 << (x - 'a');
    }
    int sets = all + 1, states = m * n * sets; /* state: cell * sets + collected keys */
    int *steps = xmalloc((size_t)states * sizeof *steps), *queue = xmalloc((size_t)states * sizeof *queue);
    int head = 0, tail = 0, result = -1;
    for (int i = 0; i < states; i++) steps[i] = -1; /* not seen */
    steps[start * sets] = 0;
    queue[tail++] = start * sets;
    while (head < tail && result < 0) {
        int state = queue[head++], cell = state / sets;
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1], keys = state % sets;
            if (r < 0 || c < 0 || r == m || c == n || grid[r][c] == '#') continue;
            char x = grid[r][c];
            if (isupper((unsigned char)x) && !(keys >> (x - 'A') & 1)) continue;
            if (islower((unsigned char)x)) keys |= 1 << (x - 'a');
            int next = (r * n + c) * sets + keys;
            if (steps[next] >= 0) continue;
            steps[next] = steps[state] + 1;
            if (keys == all && result < 0) result = steps[next];
            queue[tail++] = next;
        }
    }
    free(steps);
    free(queue);
    return result;
}
