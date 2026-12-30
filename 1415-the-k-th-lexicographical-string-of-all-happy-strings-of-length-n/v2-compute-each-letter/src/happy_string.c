#include "happy_string.h"

#include <stdlib.h>

#include "alloc.h"

char *get_happy_string(int n, int k) {
    char *out = xcalloc((size_t)n + 1, 1);
    int block = 1 << (n - 1); /* number of strings with the same letters so far */
    k--;
    if (k >= 3 * block) return out;
    out[0] = (char)('a' + k / block);
    for (int i = 1; i < n; i++) {
        k %= block;
        block /= 2;
        char smaller = out[i - 1] == 'a' ? 'b' : 'a', larger = out[i - 1] == 'c' ? 'b' : 'c';
        out[i] = k < block ? smaller : larger;
    }
    return out;
}
