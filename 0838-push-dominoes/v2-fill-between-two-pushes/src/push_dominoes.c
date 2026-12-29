#include "push_dominoes.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *push_dominoes(const char *dominoes) {
    char *d = copy_str(dominoes);
    int n = (int)strlen(d);
    for (int left = -1, i = 0; i <= n; i++) { /* left: the last pushed one before i */
        if (d[i] == '.') continue;
        char a = left < 0 ? 'L' : d[left], b = i == n ? 'R' : d[i];
        if (a == b) {
            memset(d + left + 1, a, (size_t)(i - left - 1));
        } else if (a == 'R') {
            for (int l = left + 1, r = i - 1; l < r; l++, r--) {
                d[l] = 'R';
                d[r] = 'L';
            }
        }
        left = i;
    }
    return d;
}
