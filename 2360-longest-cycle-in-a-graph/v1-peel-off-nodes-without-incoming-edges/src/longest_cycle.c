#include "longest_cycle.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int longest_cycle(const int *edges, int n) {
    int *in = xcalloc((size_t)n, sizeof *in), best = -1; /* edges into each node; -1 = removed or counted */
    for (int i = 0; i < n; i++) {
        if (edges[i] >= 0) in[edges[i]]++;
    }
    for (int i = 0; i < n; i++) {
        for (int at = i; at >= 0 && in[at] == 0; at = edges[at]) {
            in[at] = -1;
            if (edges[at] >= 0) in[edges[at]]--;
        }
    }
    for (int i = 0; i < n; i++) {
        int length = 0;
        for (int at = i; in[at] > 0; at = edges[at]) {
            in[at] = -1;
            length++;
        }
        if (length > 0) best = imax(best, length);
    }
    free(in);
    return best;
}
