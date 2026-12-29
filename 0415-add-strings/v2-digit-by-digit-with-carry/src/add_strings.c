#include "add_strings.h"

#include <string.h>

#include "vec.h"

char *add_strings(const char *num1, const char *num2) {
    StrBuf out = {0};
    int i = (int)strlen(num1) - 1, j = (int)strlen(num2) - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry > 0) {
        if (i >= 0) carry += num1[i--] - '0';
        if (j >= 0) carry += num2[j--] - '0';
        sb_char(&out, (char)('0' + carry % 10));
        carry /= 10;
    }
    for (int l = 0, r = out.len - 1; l < r; l++, r--) { /* the last digit was written first */
        char t = out.data[l];
        out.data[l] = out.data[r];
        out.data[r] = t;
    }
    return sb_take(&out);
}
