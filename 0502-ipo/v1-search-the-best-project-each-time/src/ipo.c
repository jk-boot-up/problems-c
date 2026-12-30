#include "ipo.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int find_maximized_capital(int k, int w, const int *profits, const int *capital, int n) {
    bool *done = xcalloc((size_t)n, sizeof *done);
    for (int round = 0; round < k; round++) {
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && capital[i] <= w && (best < 0 || profits[i] > profits[best])) best = i;
        }
        if (best < 0) break;
        done[best] = true;
        w += profits[best];
    }
    free(done);
    return w;
}
