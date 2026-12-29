#include "fraction_to_decimal.h"

#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "vec.h"

char *fraction_to_decimal(int numerator, int denominator) {
    long long n = llabs((long long)numerator), d = llabs((long long)denominator), rest = n % d;
    StrBuf out = {0};
    HashMap seen_at = {0}; /* remainder -> position of its digit */
    if (numerator != 0 && (numerator < 0) != (denominator < 0)) sb_char(&out, '-');
    sb_int(&out, n / d);
    if (rest != 0) sb_char(&out, '.');
    while (rest != 0) {
        const long long *at = map_find(&seen_at, rest);
        if (at) {
            sb_str(&out, "()"); /* the first of these two places is needed for the '(' */
            memmove(out.data + *at + 1, out.data + *at, (size_t)(out.len - 2 - *at));
            out.data[*at] = '(';
            break;
        }
        map_put(&seen_at, rest, out.len);
        rest *= 10;
        sb_char(&out, (char)('0' + rest / d));
        rest %= d;
    }
    map_free(&seen_at);
    return sb_take(&out);
}
