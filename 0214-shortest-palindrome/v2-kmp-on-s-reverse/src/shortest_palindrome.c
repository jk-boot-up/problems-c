#include "shortest_palindrome.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

char *shortest_palindrome(const char *s) {
    int n = (int)strlen(s), length = 2 * n + 1;
    char *t = xmalloc((size_t)length); /* s, '#' and s reversed */
    memcpy(t, s, (size_t)n);
    t[n] = '#';
    for (int i = 0; i < n; i++) t[n + 1 + i] = s[n - 1 - i];
    int *fail = xcalloc((size_t)length, sizeof *fail);
    for (int i = 1, k = 0; i < length; i++) {
        while (k > 0 && t[i] != t[k]) k = fail[k - 1];
        if (t[i] == t[k]) k++;
        fail[i] = k;
    }
    int added = n - fail[length - 1];
    char *result = xmalloc((size_t)(added + n) + 1);
    memcpy(result, t + n + 1, (size_t)added);
    strcpy(result + added, s);
    free(t);
    free(fail);
    return result;
}
