#include "largest_palindrome.h"

#include "vec.h"

char *largest_palindromic(const char *num) {
    int count[10] = {0}, middle = -1;
    for (; *num; num++) count[*num - '0']++;
    StrBuf out = {0}; /* the left half first */
    for (int d = 9; d >= 0; d--) {
        if (middle < 0 && count[d] % 2 == 1) middle = d;
        if (d == 0 && out.len == 0) break;
        for (int i = 0; i < count[d] / 2; i++) sb_char(&out, (char)('0' + d));
    }
    int half = (int)out.len;
    if (middle >= 0) sb_char(&out, (char)('0' + middle));
    while (half > 0) sb_char(&out, out.data[--half]);
    if (out.len == 0) sb_char(&out, '0');
    return sb_take(&out);
}
