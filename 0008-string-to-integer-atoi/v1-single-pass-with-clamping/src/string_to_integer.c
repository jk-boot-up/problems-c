#include "string_to_integer.h"

#include <limits.h>

int my_atoi(const char *s) {
    int sign = 1, result = 0;
    while (*s == ' ') s++;
    if (*s == '+' || *s == '-') sign = *s++ == '-' ? -1 : 1;
    for (; *s >= '0' && *s <= '9'; s++) {
        int d = *s - '0';
        if (result > (INT_MAX - d) / 10) return sign == 1 ? INT_MAX : INT_MIN;
        result = result * 10 + d;
    }
    return sign * result;
}
