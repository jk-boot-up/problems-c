#include "most_stones_removed.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static void visit(int (*stones)[2], int n, int i, bool *seen) {
    seen[i] = true;
    for (int j = 0; j < n; j++) {
        bool linked = stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1];
        if (linked && !seen[j]) visit(stones, n, j, seen);
    }
}

int remove_stones(int (*stones)[2], int n) {
    bool *seen = xcalloc((size_t)n, sizeof *seen);
    int groups = 0;
    for (int i = 0; i < n; i++) {
        if (seen[i]) continue;
        groups++;
        visit(stones, n, i, seen);
    }
    free(seen);
    return n - groups; /* one stone of each group stays */
}
