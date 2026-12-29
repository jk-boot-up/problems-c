#include "reorganize_string.h"

#include <string.h>

#include "util.h"

char *reorganize_string(const char *s) {
    int count[26] = {0}, n = (int)strlen(s), top = 0, pos = 0;
    for (int i = 0; i < n; i++) count[s[i] - 'a']++;
    for (int c = 1; c < 26; c++) {
        if (count[c] > count[top]) top = c;
    }
    if (count[top] > (n + 1) / 2) return copy_str("");
    char *out = copy_str(s);
    for (int k = 0; k < 26; k++) {
        int c = k == 0 ? top : k == top ? 0 : k; /* the most frequent letter first */
        for (; count[c] > 0; count[c]--) {
            if (pos >= n) pos = 1; /* the even places are full */
            out[pos] = (char)('a' + c);
            pos += 2;
        }
    }
    return out;
}
