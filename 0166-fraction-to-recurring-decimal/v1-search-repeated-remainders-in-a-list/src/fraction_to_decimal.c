#include "fraction_to_decimal.h"

#include <stdlib.h>

#include "vec.h"

char *fraction_to_decimal(int numerator, int denominator) {
    long long a = llabs((long long)numerator), b = llabs((long long)denominator), rest = a % b;
    Vec remainders = {0}; /* the digit i results from the remainder i */
    StrBuf digits = {0}, out = {0};
    int start = 0;
    while (rest != 0) {
        for (start = 0; start < remainders.len && remainders.data[start] != rest;) start++;
        if (start < remainders.len) break;
        vec_push(&remainders, (int)rest);
        sb_char(&digits, (char)('0' + 10 * rest / b));
        rest = 10 * rest % b;
    }
    if (numerator != 0 && (numerator < 0) != (denominator < 0)) sb_char(&out, '-');
    sb_int(&out, a / b);
    if (digits.len > 0) sb_char(&out, '.');
    if (rest == 0) {
        sb_mem(&out, digits.data, digits.len);
    } else {
        sb_mem(&out, digits.data, start);
        sb_char(&out, '(');
        sb_mem(&out, digits.data + start, digits.len - start);
        sb_char(&out, ')');
    }
    vec_free(&remainders);
    free(digits.data);
    return sb_take(&out);
}
