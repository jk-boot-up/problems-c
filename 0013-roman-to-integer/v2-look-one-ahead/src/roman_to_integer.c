#include "roman_to_integer.h"

static int value(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default: return 0; /* the end of the string */
    }
}

int roman_to_int(const char *s) {
    int total = 0;
    for (; *s; s++) {
        int v = value(s[0]);
        if (v < value(s[1])) {
            total -= v;
        } else {
            total += v;
        }
    }
    return total;
}
