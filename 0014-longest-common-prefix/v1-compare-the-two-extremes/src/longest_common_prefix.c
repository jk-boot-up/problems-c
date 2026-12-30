#include "longest_common_prefix.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

char *longest_common_prefix(char *const *strs, int n) {
    char **sorted = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, strs, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_str);
    const char *first = sorted[0], *last = sorted[n - 1];
    int length = 0;
    while (first[length] && first[length] == last[length]) length++;
    free(sorted);
    return copy_mem(first, length);
}
