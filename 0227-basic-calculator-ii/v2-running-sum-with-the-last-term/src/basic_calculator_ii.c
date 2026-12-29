#include "basic_calculator_ii.h"

#include <ctype.h>
#include <string.h>

int calculate(const char *s) {
    long long result = 0, last = 0, num = 0;
    char op = '+';
    for (int i = 0, n = (int)strlen(s); i <= n; i++) {
        char c = i < n ? s[i] : '+'; /* the end closes the last term */
        if (c == ' ') continue;
        if (isdigit((unsigned char)c)) {
            num = num * 10 + (c - '0');
            continue;
        }
        if (op == '*') {
            last *= num;
        } else if (op == '/') {
            last /= num;
        } else {
            result += last;
            last = op == '+' ? num : -num;
        }
        op = c;
        num = 0;
    }
    return (int)(result + last);
}
