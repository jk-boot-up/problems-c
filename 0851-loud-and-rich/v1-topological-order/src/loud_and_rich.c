#include "loud_and_rich.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

void loud_and_rich(int (*richer)[2], int count, const int *quiet, int n, int *answer) {
    Vec *below = xcalloc((size_t)n, sizeof *below);
    int *waiting = xcalloc((size_t)n, sizeof *waiting), *ready = xmalloc((size_t)n * sizeof *ready), head = 0, tail = 0;
    for (int i = 0; i < count; i++) {
        vec_push(&below[richer[i][0]], richer[i][1]);
        waiting[richer[i][1]]++;
    }
    for (int i = 0; i < n; i++) {
        answer[i] = i;
        if (waiting[i] == 0) ready[tail++] = i;
    }
    while (head < tail) {
        int x = ready[head++];
        for (int i = 0; i < below[x].len; i++) {
            int y = below[x].data[i];
            if (quiet[answer[x]] < quiet[answer[y]]) answer[y] = answer[x];
            if (--waiting[y] == 0) ready[tail++] = y;
        }
    }
    for (int i = 0; i < n; i++) vec_free(&below[i]);
    free(below);
    free(waiting);
    free(ready);
}
