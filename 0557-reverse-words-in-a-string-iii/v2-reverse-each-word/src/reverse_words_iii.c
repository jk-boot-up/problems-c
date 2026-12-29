#include "reverse_words_iii.h"

#include <string.h>

#include "util.h"

char *reverse_words(const char *s) {
    char *a = copy_str(s);
    int n = (int)strlen(a);
    for (int start = 0; start < n;) {
        int end = start;
        while (end < n && a[end] != ' ') end++;
        for (int l = start, r = end - 1; l < r; l++, r--) {
            char t = a[l];
            a[l] = a[r];
            a[r] = t;
        }
        start = end + 1;
    }
    return a;
}
