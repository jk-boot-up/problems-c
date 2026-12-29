#include "second_largest_digit.h"

#include <ctype.h>
#include <stdbool.h>

int second_highest(const char *s) {
    bool seen[10] = {false};
    for (; *s; s++) {
        if (isdigit((unsigned char)*s)) seen[*s - '0'] = true;
    }
    int d = 9, found = 0;
    while (d >= 0 && (found += seen[d]) < 2) d--;
    return d;
}
