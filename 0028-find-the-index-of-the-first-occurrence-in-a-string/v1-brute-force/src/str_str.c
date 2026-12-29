#include "str_str.h"

#include <string.h>

int str_str(const char *haystack, const char *needle) {
    int n = (int)strlen(haystack), m = (int)strlen(needle);
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && haystack[i + j] == needle[j]) {
            j++;
        }
        if (j == m) {
            return i;
        }
    }
    return -1;
}
