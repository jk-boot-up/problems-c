#include "broken_calculator.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int broken_calc(int start_value, int target) {
    int limit = imax(start_value, 2 * target);
    int *steps = xmalloc(((size_t)limit + 1) * sizeof *steps), *queue = xmalloc(((size_t)limit + 1) * sizeof *queue);
    int head = 0, tail = 0;
    for (int i = 0; i <= limit; i++) steps[i] = -1; /* not visited */
    steps[start_value] = 0;
    queue[tail++] = start_value;
    while (steps[target] < 0) {
        int x = queue[head++], next[] = {2 * x, x - 1};
        for (int i = 0; i < 2; i++) {
            int y = next[i];
            if (y < 1 || y > limit || steps[y] >= 0) continue;
            steps[y] = steps[x] + 1;
            queue[tail++] = y;
        }
    }
    int result = steps[target];
    free(steps);
    free(queue);
    return result;
}
