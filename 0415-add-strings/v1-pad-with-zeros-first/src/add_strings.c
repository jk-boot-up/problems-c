#include "add_strings.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Returns num with zeros in front, so that it has n digits. */
static char *pad(const char *num, int n) {
    int zeros = n - (int)strlen(num);
    char *text = xmalloc((size_t)n + 1);
    memset(text, '0', (size_t)zeros);
    strcpy(text + zeros, num);
    return text;
}

char *add_strings(const char *num1, const char *num2) {
    int n = imax((int)strlen(num1), (int)strlen(num2)), carry = 0;
    char *a = pad(num1, n), *b = pad(num2, n), *sum = xmalloc((size_t)n + 1);
    for (int i = n - 1; i >= 0; i--) {
        carry += a[i] - '0' + b[i] - '0';
        sum[i + 1] = (char)('0' + carry % 10);
        carry /= 10;
    }
    sum[0] = '1';
    char *result = carry == 1 ? copy_mem(sum, n + 1) : copy_mem(sum + 1, n);
    free(a);
    free(b);
    free(sum);
    return result;
}
