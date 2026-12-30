#include "multiply_strings.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Returns a + b and frees a. */
static char *add(char *a, const char *b) {
    int i = (int)strlen(a), j = (int)strlen(b), k = imax(i, j) + 1, carry = 0;
    char *sum = xmalloc((size_t)k + 1);
    sum[k] = '\0';
    while (i > 0 || j > 0 || carry > 0) {
        if (i > 0) carry += a[--i] - '0';
        if (j > 0) carry += b[--j] - '0';
        sum[--k] = (char)('0' + carry % 10);
        carry /= 10;
    }
    memmove(sum, sum + k, strlen(sum + k) + 1); /* k is 1 if there was no final carry */
    free(a);
    return sum;
}

char *multiply(const char *num1, const char *num2) {
    if (*num1 == '0' || *num2 == '0') return copy_str("0");
    char *total = copy_str("");
    for (const char *digit = num2; *digit; digit++) {
        StrBuf shifted = {0}; /* total * 10 */
        sb_str(&shifted, total);
        if (*total) sb_char(&shifted, '0');
        free(total);
        total = sb_take(&shifted);
        for (int times = *digit - '0'; times > 0; times--) total = add(total, num1);
    }
    return total;
}
