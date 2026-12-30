#include "jump_to_equal_values.h"

#include <stdlib.h>

#include "alloc.h"

int min_jumps(const int *arr, int n) {
    int *steps = xmalloc((size_t)n * sizeof *steps), *queue = xmalloc((size_t)n * sizeof *queue), head = 0, tail = 0;
    for (int i = 0; i < n; i++) steps[i] = -1; /* not seen */
    steps[0] = 0;
    queue[tail++] = 0;
    while (steps[n - 1] < 0) {
        int i = queue[head++];
        for (int j = 0; j < n; j++) {
            if (steps[j] >= 0 || (arr[j] != arr[i] && abs(i - j) != 1)) continue;
            steps[j] = steps[i] + 1;
            queue[tail++] = j;
        }
    }
    int result = steps[n - 1];
    free(steps);
    free(queue);
    return result;
}
