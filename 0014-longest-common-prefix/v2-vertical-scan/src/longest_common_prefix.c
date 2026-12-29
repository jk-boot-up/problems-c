#include "longest_common_prefix.h"

#include "util.h"

char *longest_common_prefix(char *const *strs, int n) {
    const char *first = strs[0];
    for (int c = 0; first[c]; c++) {
        for (int i = 1; i < n; i++) {
            if (strs[i][c] != first[c]) { /* also true at the end of strs[i] */
                return copy_mem(first, c);
            }
        }
    }
    return copy_str(first);
}
