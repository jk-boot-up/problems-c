#include "valid_number.h"

#include <stdbool.h>

bool is_number(const char *s) {
    bool digits = false, dot = false, exponent = false;
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c >= '0' && c <= '9') {
            digits = true;
        } else if (c == '+' || c == '-') {
            if (i > 0 && s[i - 1] != 'e' && s[i - 1] != 'E') return false;
        } else if (c == '.') {
            if (dot || exponent) return false;
            dot = true;
        } else if (c == 'e' || c == 'E') {
            if (exponent || !digits) return false;
            exponent = true;
            digits = false; /* the exponent needs its own digits */
        } else {
            return false;
        }
    }
    return digits;
}
