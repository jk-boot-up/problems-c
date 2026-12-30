#include "dominant_ones.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int number_of_substrings(const char *s) {
    int n = (int)strlen(s), total = 0;
    int *before = xcalloc((size_t)n + 1, sizeof *before); /* places from 1 on: the last zero before each place, or 0 */
    for (int i = 1; i <= n; i++) before[i] = i == 1 || s[i - 2] == '0' ? i - 1 : before[i - 1];
    for (int end = 1; end <= n; end++) {
        int zeros = s[end - 1] == '0';
        for (int start = end; start > 0 && zeros * zeros <= n; start = before[start], zeros++) {
            int ones = end - before[start] - zeros;
            if (ones >= zeros * zeros) total += imin(start - before[start], ones - zeros * zeros + 1);
        }
    }
    free(before);
    return total;
}
