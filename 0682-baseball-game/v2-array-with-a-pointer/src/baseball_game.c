#include "baseball_game.h"

#include <stdlib.h>

#include "alloc.h"

int cal_points(char *const *operations, int n) {
    int *scores = xmalloc((size_t)n * sizeof *scores), size = 0, total = 0;
    for (int i = 0; i < n; i++) {
        const char *op = operations[i];
        if (*op == 'C') {
            total -= scores[--size];
            continue;
        }
        if (*op == 'D') scores[size] = 2 * scores[size - 1];
        else if (*op == '+') scores[size] = scores[size - 1] + scores[size - 2];
        else scores[size] = atoi(op);
        total += scores[size++];
    }
    free(scores);
    return total;
}
