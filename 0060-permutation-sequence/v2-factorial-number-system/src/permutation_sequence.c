#include "permutation_sequence.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

char *get_permutation(int n, int k) {
    char digits[] = "123456789", *out = xmalloc((size_t)n + 1);
    int block = 1; /* number of permutations with the same digits so far */
    for (int i = 2; i <= n; i++) block *= i;
    k--;
    for (int i = 0; i < n; i++) {
        block /= n - i;
        char *digit = digits + k / block;
        out[i] = *digit;
        memmove(digit, digit + 1, strlen(digit)); /* with the '\0' at the end */
        k %= block;
    }
    out[n] = '\0';
    return out;
}
