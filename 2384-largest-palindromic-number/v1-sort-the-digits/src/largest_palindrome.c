#include "largest_palindrome.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

char *largest_palindromic(const char *num) {
    int n = (int)strlen(num);
    char *digits = copy_str(num), middle = '\0';
    qsort(digits, (size_t)n, 1, cmp_char);
    StrBuf out = {0}; /* the left half first */
    for (int i = n - 1; i >= 0; i--) {
        if (i > 0 && digits[i] == digits[i - 1]) {
            if (digits[i] != '0' || out.len > 0) sb_char(&out, digits[i]);
            i--;
        } else if (!middle) {
            middle = digits[i];
        }
    }
    int half = (int)out.len;
    if (middle) sb_char(&out, middle);
    while (half > 0) sb_char(&out, out.data[--half]);
    if (out.len == 0) sb_char(&out, '0');
    free(digits);
    return sb_take(&out);
}
