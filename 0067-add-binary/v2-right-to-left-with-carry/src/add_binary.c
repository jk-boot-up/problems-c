#include "add_binary.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

char *add_binary(const char *a, const char *b) {
    int i = (int)strlen(a), j = (int)strlen(b), k = imax(i, j) + 1, carry = 0;
    char *sum = xmalloc((size_t)k + 1);
    sum[k] = '\0';
    while (i > 0 || j > 0 || carry > 0) {
        if (i > 0) carry += a[--i] - '0';
        if (j > 0) carry += b[--j] - '0';
        sum[--k] = (char)('0' + carry % 2);
        carry /= 2;
    }
    memmove(sum, sum + k, strlen(sum + k) + 1); /* k is 1 if there was no final carry */
    return sum;
}
