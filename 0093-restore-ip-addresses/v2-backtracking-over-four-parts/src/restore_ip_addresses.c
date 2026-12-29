#include "restore_ip_addresses.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

/* text holds the parts chosen so far, each followed by a point. */
static void backtrack(const char *s, int parts, char *text, int size, StrVec *out) {
    if (parts == 4) {
        if (!*s) strvec_push(out, copy_mem(text, size - 1)); /* without the last point */
        return;
    }
    int value = 0;
    for (int length = 1; length <= 3 && s[length - 1]; length++) {
        value = 10 * value + s[length - 1] - '0';
        if ((length > 1 && s[0] == '0') || value > 255) break;
        memcpy(text + size, s, (size_t)length);
        text[size + length] = '.';
        backtrack(s + length, parts + 1, text, size + length + 1, out);
    }
}

StrVec restore_ip_addresses(const char *s) {
    StrVec out = {0};
    char text[16];
    backtrack(s, 0, text, 0, &out);
    return out;
}
