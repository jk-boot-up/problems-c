#include "robot_collisions.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec survived_robots_healths(const int *positions, const int *healths, const char *directions, int n) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order), *health = copy_ints(healths, n); /* {position, index} */
    for (int i = 0; i < n; i++) {
        order[i][0] = positions[i];
        order[i][1] = i;
    }
    qsort(order, (size_t)n, sizeof *order, cmp_first);
    Vec right = {0}, out = {0}; /* right: stack of robots */
    for (int k = 0; k < n; k++) {
        int i = order[k][1];
        if (directions[i] == 'R') {
            vec_push(&right, i);
            continue;
        }
        while (health[i] > 0 && right.len > 0) {
            int j = vec_top(&right), a = health[i], b = health[j];
            health[i] = a > b ? a - 1 : 0;
            health[j] = b > a ? b - 1 : 0;
            if (health[j] == 0) vec_pop(&right);
        }
    }
    for (int i = 0; i < n; i++) {
        if (health[i] > 0) vec_push(&out, health[i]);
    }
    free(order);
    free(health);
    vec_free(&right);
    return out;
}
