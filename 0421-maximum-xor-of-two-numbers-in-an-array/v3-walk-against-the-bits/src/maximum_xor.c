#include "maximum_xor.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int find_maximum_xor(const int *nums, int n) {
    int (*child)[2] = xcalloc(31 * (size_t)n + 1, sizeof *child), size = 1, best = 0; /* node 0 is the root, 0 no child */
    for (int i = 0; i < n; i++) {
        int node = 0, partner = 0, xor = 0;
        for (int b = 30; b >= 0; b--) {
            int bit = nums[i] >> b & 1;
            if (child[node][bit] == 0) child[node][bit] = size++;
            node = child[node][bit];
        }
        for (int b = 30; b >= 0; b--) {
            int wanted = 1 - (nums[i] >> b & 1);
            bool found = child[partner][wanted] != 0;
            if (found) xor |= 1 << b;
            partner = child[partner][found ? wanted : 1 - wanted];
        }
        best = imax(best, xor);
    }
    free(child);
    return best;
}
