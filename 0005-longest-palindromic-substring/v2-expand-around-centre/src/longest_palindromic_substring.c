#include "longest_palindromic_substring.h"

#include <string.h>

#include "util.h"

char *longest_palindrome(const char *s) {
    int n = (int)strlen(s), best_start = 0, best_len = 0;
    for (int center = 0; center < 2 * n - 1; center++) { /* the letters and the gaps between them */
        int l = center / 2, r = l + center % 2;
        while (l >= 0 && r < n && s[l] == s[r]) {
            l--;
            r++;
        }
        if (r - l - 1 > best_len) {
            best_len = r - l - 1;
            best_start = l + 1;
        }
    }
    return copy_mem(s + best_start, best_len);
}
