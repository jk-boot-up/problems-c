#include "remove_occurrences.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

char *remove_occurrences(const char *s, const char *part) {
    int m = (int)strlen(part), size = 0;
    int *fail = xcalloc((size_t)m, sizeof *fail);              /* longest border of each beginning of part */
    int *matched = xcalloc(strlen(s) + 1, sizeof *matched);    /* matched[i]: letters of part at the end of the first i */
    char *out = xmalloc(strlen(s) + 1);
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && part[i] != part[k]) k = fail[k - 1];
        if (part[i] == part[k]) k++;
        fail[i] = k;
    }
    for (; *s; s++) {
        int k = matched[size];
        while (k > 0 && *s != part[k]) k = fail[k - 1];
        if (*s == part[k]) k++;
        out[size++] = *s;
        if (k == m) size -= m; /* matched[size] is still valid */
        else matched[size] = k;
    }
    out[size] = '\0';
    free(fail);
    free(matched);
    return out;
}
