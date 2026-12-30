#include "all_binary_codes.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool has_all_codes(const char *s, int k) {
    int n = (int)strlen(s), codes = 1 << k, missing = codes, window = 0;
    if (n - k + 1 < codes) return false;
    bool *seen = xcalloc((size_t)codes, sizeof *seen);
    for (int i = 0; i < n && missing > 0; i++) {
        window = (window << 1 | (s[i] - '0')) & (codes - 1);
        if (i < k - 1 || seen[window]) continue;
        seen[window] = true;
        missing--;
    }
    free(seen);
    return missing == 0;
}
