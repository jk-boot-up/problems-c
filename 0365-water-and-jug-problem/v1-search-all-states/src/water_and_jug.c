#include "water_and_jug.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

bool can_measure_water(int x, int y, int target) {
    int columns = y + 1, states = (x + 1) * columns; /* state a * columns + b: a and b litres in the jugs */
    bool *seen = xcalloc((size_t)states, sizeof *seen), found = false;
    int *queue = xmalloc((size_t)states * sizeof *queue), head = 0, tail = 0;
    seen[0] = true;
    queue[tail++] = 0;
    while (head < tail && !found) {
        int a = queue[head] / columns, b = queue[head] % columns;
        head++;
        found = a + b == target;
        int right = imin(a, y - b), left = imin(b, x - a); /* litres that can be poured */
        int next[6][2] = {{x, b}, {a, y}, {0, b}, {a, 0}, {a - right, b + right}, {a + left, b - left}};
        for (int i = 0; i < 6; i++) {
            int state = next[i][0] * columns + next[i][1];
            if (seen[state]) continue;
            seen[state] = true;
            queue[tail++] = state;
        }
    }
    free(seen);
    free(queue);
    return found;
}
