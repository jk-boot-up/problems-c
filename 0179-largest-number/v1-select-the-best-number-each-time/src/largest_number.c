#include "largest_number.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

/* Returns whether the text of a followed by b is larger than b followed by a. */
static bool better(int a, int b) {
    char ab[24], ba[24];
    snprintf(ab, sizeof ab, "%d%d", a, b);
    snprintf(ba, sizeof ba, "%d%d", b, a);
    return strcmp(ab, ba) > 0;
}

char *largest_number(const int *nums, int n) {
    int *rest = copy_ints(nums, n);
    StrBuf out = {0};
    for (int i = 0; i < n; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (better(rest[j], rest[best])) best = j;
        }
        swap_int(&rest[i], &rest[best]);
        sb_int(&out, rest[i]);
    }
    free(rest);
    if (out.data[0] == '0') out.len = 1; /* all numbers are 0 */
    return sb_take(&out);
}
