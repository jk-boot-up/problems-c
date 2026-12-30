#include "str_str.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int str_str(const char *haystack, const char *needle) {
    int n = (int)strlen(haystack), m = (int)strlen(needle);
    int *lps = xcalloc((size_t)m, sizeof *lps); /* longest proper prefix of needle[0..i] that is also its suffix */
    for (int i = 1, len = 0; i < m; ) {
        if (needle[i] == needle[len]) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }
    int found = -1;
    for (int i = 0, j = 0; i < n && found < 0; ) {
        if (haystack[i] == needle[j]) {
            i++;
            j++;
            if (j == m) {
                found = i - m;
            }
        } else if (j > 0) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }
    free(lps);
    return found;
}
