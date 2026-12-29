#include "largest_number.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

/* a comes first if the text of a followed by b is larger than b followed by a. */
static int by_concatenation(const void *a, const void *b) {
    char ab[24], ba[24];
    snprintf(ab, sizeof ab, "%d%d", *(const int *)a, *(const int *)b);
    snprintf(ba, sizeof ba, "%d%d", *(const int *)b, *(const int *)a);
    return strcmp(ba, ab);
}

char *largest_number(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    StrBuf out = {0};
    qsort(sorted, (size_t)n, sizeof *sorted, by_concatenation);
    for (int i = 0; i < n; i++) sb_int(&out, sorted[i]);
    if (sorted[0] == 0) out.len = 1; /* all numbers are 0 */
    free(sorted);
    return sb_take(&out);
}
