#include "steps_to_one.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int num_steps(const char *s) {
    int n = (int)strlen(s), steps = 0;
    char *bits = xmalloc((size_t)n + 1); /* room for one more digit */
    memcpy(bits, s, (size_t)n);
    for (; n > 1; steps++) {
        if (bits[n - 1] == '0') {
            n--;
            continue;
        }
        int i = n - 1;
        while (i >= 0 && bits[i] == '1') bits[i--] = '0';
        if (i >= 0) {
            bits[i] = '1';
        } else { /* only ones: the result is a 1 with n zeros */
            bits[0] = '1';
            bits[n++] = '0';
        }
    }
    free(bits);
    return steps;
}
