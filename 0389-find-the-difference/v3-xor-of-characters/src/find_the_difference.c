#include "find_the_difference.h"

char find_the_difference(const char *s, const char *t) {
    char x = 0;
    for (; *s; s++) x ^= *s;
    for (; *t; t++) x ^= *t;
    return x;
}
