#include "roman_to_integer.h"

#include <string.h>

static int value(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        default: return 1000;
    }
}

int roman_to_int(const char *s) {
    int sum = 0;
    for (const char *c = s; *c; c++) sum += value(*c);
    if (strstr(s, "IV") || strstr(s, "IX")) sum -= 2;
    if (strstr(s, "XL") || strstr(s, "XC")) sum -= 20;
    if (strstr(s, "CD") || strstr(s, "CM")) sum -= 200;
    return sum;
}
