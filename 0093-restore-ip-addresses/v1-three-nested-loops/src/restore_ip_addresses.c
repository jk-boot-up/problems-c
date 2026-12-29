#include "restore_ip_addresses.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "util.h"
#include "vec.h"

/* Returns whether these digits are a number from 0 to 255 without a 0 in front. */
static bool valid(const char *part, int length) {
    if (length > 3 || (length > 1 && part[0] == '0')) return false;
    int value = 0;
    for (int i = 0; i < length; i++) value = 10 * value + part[i] - '0';
    return value <= 255;
}

StrVec restore_ip_addresses(const char *s) {
    StrVec out = {0};
    int n = (int)strlen(s);
    for (int a = 1; a <= 3; a++) {
        for (int b = a + 1; b <= a + 3; b++) {
            for (int c = b + 1; c <= b + 3 && c < n; c++) {
                if (!valid(s, a) || !valid(s + a, b - a) || !valid(s + b, c - b) || !valid(s + c, n - c)) continue;
                char text[16];
                snprintf(text, sizeof text, "%.*s.%.*s.%.*s.%s", a, s, b - a, s + a, c - b, s + b, s + c);
                strvec_push(&out, copy_str(text));
            }
        }
    }
    return out;
}
