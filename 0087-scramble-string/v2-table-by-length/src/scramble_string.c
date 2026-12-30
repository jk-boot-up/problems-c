#include "scramble_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool is_scramble(const char *s1, const char *s2) {
    int n = (int)strlen(s1);
    bool (*ok)[n][n] = xcalloc((size_t)(n + 1), sizeof *ok); /* ok[length][start in s1][start in s2] */
    for (int length = 1; length <= n; length++) {
        for (int i = 0; i + length <= n; i++) {
            for (int j = 0; j + length <= n; j++) {
                bool fits = length == 1 && s1[i] == s2[j];
                for (int k = 1; k < length && !fits; k++) {
                    fits = (ok[k][i][j] && ok[length - k][i + k][j + k]) || (ok[k][i][j + length - k] && ok[length - k][i + k][j]);
                }
                ok[length][i][j] = fits;
            }
        }
    }
    bool result = ok[n][0][0];
    free(ok);
    return result;
}
