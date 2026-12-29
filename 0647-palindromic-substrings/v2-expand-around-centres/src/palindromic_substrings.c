#include "palindromic_substrings.h"

#include <string.h>

int count_substrings(const char *s) {
    int n = (int)strlen(s), count = 0;
    for (int c = 0; c < 2 * n - 1; c++) { /* the letters and the gaps between them */
        int l = c / 2, r = l + c % 2;
        while (l >= 0 && r < n && s[l] == s[r]) {
            count++;
            l--;
            r++;
        }
    }
    return count;
}
