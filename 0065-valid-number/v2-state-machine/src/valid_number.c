#include "valid_number.h"

#include <stdbool.h>

/* NEXT[state][kind], or -1; the kinds are sign, digit, point, e. */
static const int NEXT[8][4] = {
    {1, 2, 3, -1},   /* 0: start */
    {-1, 2, 3, -1},  /* 1: after the sign */
    {-1, 2, 4, 5},   /* 2: digits (may end) */
    {-1, 4, -1, -1}, /* 3: point without digits in front */
    {-1, 4, -1, 5},  /* 4: point after digits, or digits after it (may end) */
    {6, 7, -1, -1},  /* 5: after e */
    {-1, 7, -1, -1}, /* 6: after the sign of the exponent */
    {-1, 7, -1, -1}, /* 7: digits of the exponent (may end) */
};

bool is_number(const char *s) {
    int state = 0;
    for (; *s; s++) {
        int kind;
        if (*s == '+' || *s == '-') kind = 0;
        else if (*s >= '0' && *s <= '9') kind = 1;
        else if (*s == '.') kind = 2;
        else if (*s == 'e' || *s == 'E') kind = 3;
        else return false;
        state = NEXT[state][kind];
        if (state < 0) return false;
    }
    return state == 2 || state == 4 || state == 7;
}
