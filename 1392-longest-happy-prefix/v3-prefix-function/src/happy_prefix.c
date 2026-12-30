#include "happy_prefix.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

char *longest_prefix(const char *s) {
    int n = (int)strlen(s), *border = xcalloc((size_t)n, sizeof *border);
    for (int i = 1, length = 0; i < n; i++) {
        while (length > 0 && s[i] != s[length]) length = border[length - 1];
        if (s[i] == s[length]) length++;
        border[i] = length;
    }
    char *result = copy_mem(s, border[n - 1]);
    free(border);
    return result;
}
