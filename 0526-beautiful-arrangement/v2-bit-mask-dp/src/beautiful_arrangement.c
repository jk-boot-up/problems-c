#include "beautiful_arrangement.h"

#include <stdlib.h>

#include "alloc.h"

int count_arrangement(int n) {
    int size = 1 << n, *ways = xcalloc((size_t)size, sizeof *ways); /* for the set of numbers on the first places */
    ways[0] = 1;
    for (int set = 0; set < size; set++) {
        if (ways[set] == 0) continue;
        int position = __builtin_popcount((unsigned)set) + 1;
        for (int x = 1; x <= n; x++) {
            int bit = 1 << (x - 1);
            if (!(set & bit) && (x % position == 0 || position % x == 0)) ways[set | bit] += ways[set];
        }
    }
    int result = ways[size - 1];
    free(ways);
    return result;
}
