#include "distinct_subsequences.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int num_distinct(const char *s, const char *t) {
    int n = (int)strlen(t);
    /* Unsigned: counts that do not matter for the answer may overflow, which is only allowed for unsigned types. */
    uint64_t *ways = xcalloc((size_t)n + 1, sizeof *ways);
    ways[0] = 1;
    for (; *s; s++) {
        for (int j = n; j >= 1; j--) {
            if (t[j - 1] == *s) ways[j] += ways[j - 1];
        }
    }
    int result = (int)ways[n];
    free(ways);
    return result;
}
