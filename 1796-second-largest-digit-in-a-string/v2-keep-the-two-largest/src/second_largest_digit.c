#include "second_largest_digit.h"

#include <ctype.h>

int second_highest(const char *s) {
    int first = -1, second = -1;
    for (; *s; s++) {
        if (!isdigit((unsigned char)*s)) continue;
        int d = *s - '0';
        if (d > first) {
            second = first;
            first = d;
        } else if (d < first && d > second) {
            second = d;
        }
    }
    return second;
}
