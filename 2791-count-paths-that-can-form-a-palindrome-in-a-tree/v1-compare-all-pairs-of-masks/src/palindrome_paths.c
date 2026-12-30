#include "palindrome_paths.h"

#include <stdlib.h>

#include "alloc.h"

long long count_palindrome_paths(const int *parent, int n, const char *s) {
    int *mask = xcalloc((size_t)n, sizeof *mask); /* parity of each letter on the way from the root */
    long long pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int v = i; v > 0; v = parent[v]) mask[i] ^= 1 << (s[v] - 'a');
        for (int j = 0; j < i; j++) {
            int odd = mask[i] ^ mask[j];
            pairs += (odd & (odd - 1)) == 0;
        }
    }
    free(mask);
    return pairs;
}
