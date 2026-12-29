#include "string_to_integer.h"

#include <limits.h>

#include "util.h"

typedef enum { START, SIGN, NUMBER, END } State;

/* The next state after a space, a sign, a digit or any other character. */
static const State NEXT[3][4] = {
    {START, SIGN, NUMBER, END},
    {END, END, NUMBER, END},
    {END, END, NUMBER, END}};

int my_atoi(const char *s) {
    State state = START;
    int sign = 1;
    long long value = 0;
    for (; *s; s++) {
        int kind = *s == ' ' ? 0 : *s == '+' || *s == '-' ? 1 : *s >= '0' && *s <= '9' ? 2 : 3;
        state = NEXT[state][kind];
        if (state == END) break;
        if (state == SIGN && *s == '-') sign = -1;
        if (state == NUMBER) value = lmin(10 * value + *s - '0', sign > 0 ? INT_MAX : 1LL + INT_MAX);
    }
    return (int)(sign * value);
}
