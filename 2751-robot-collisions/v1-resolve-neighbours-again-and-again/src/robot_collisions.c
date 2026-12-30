#include "robot_collisions.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec survived_robots_healths(const int *positions, const int *healths, const char *directions, int n) {
    int (*line)[2] = xmalloc((size_t)n * sizeof *line), size = n; /* {position, index} of the robots that are left */
    int *health = copy_ints(healths, n);
    for (int i = 0; i < n; i++) {
        line[i][0] = positions[i];
        line[i][1] = i;
    }
    qsort(line, (size_t)n, sizeof *line, cmp_first);
    for (int k = 0; k + 1 < size;) {
        int a = line[k][1], b = line[k + 1][1];
        if (directions[a] != 'R' || directions[b] != 'L') {
            k++;
            continue;
        }
        int from = k, gone = 1; /* which places of the line become free */
        if (health[a] == health[b]) {
            health[a] = health[b] = 0;
            gone = 2;
        } else if (health[a] > health[b]) {
            health[a]--;
            health[b] = 0;
            from = k + 1;
        } else {
            health[b]--;
            health[a] = 0;
        }
        size -= gone;
        memmove(line + from, line + from + gone, (size_t)(size - from) * sizeof *line);
        k = 0;
    }
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (health[i] > 0) vec_push(&out, health[i]);
    }
    free(line);
    free(health);
    return out;
}
