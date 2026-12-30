#include "shortest_palindrome.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

static bool palindrome(const char *s, int end) {
    for (int i = 0, j = end - 1; i < j; i++, j--) {
        if (s[i] != s[j]) return false;
    }
    return true;
}

char *shortest_palindrome(const char *s) {
    int n = (int)strlen(s), end = n;
    while (end > 0 && !palindrome(s, end)) end--;
    char *result = xmalloc((size_t)(2 * n - end) + 1);
    for (int i = 0; i < n - end; i++) result[i] = s[n - 1 - i];
    strcpy(result + n - end, s);
    return result;
}
