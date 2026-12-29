#include "closest_palindrome.h"

#include <stdbool.h>
#include <stdlib.h>

#include "vec.h"

static bool is_palindrome(long long x) {
    long long reversed = 0;
    for (long long rest = x; rest > 0; rest /= 10) reversed = 10 * reversed + rest % 10;
    return reversed == x;
}

char *nearest_palindromic(const char *n) {
    long long number = strtoll(n, NULL, 10), result = -1;
    for (long long distance = 1; result < 0; distance++) {
        if (number >= distance && is_palindrome(number - distance)) result = number - distance;
        else if (is_palindrome(number + distance)) result = number + distance;
    }
    StrBuf out = {0};
    sb_int(&out, result);
    return sb_take(&out);
}
