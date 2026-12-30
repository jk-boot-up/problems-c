#include "interleaving_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool is_interleave(const char *s1, const char *s2, const char *s3) {
    int m = (int)strlen(s1), n = (int)strlen(s2);
    if (m + n != (int)strlen(s3)) return false;
    bool *ok = xcalloc((size_t)n + 1, sizeof *ok);
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0 && j == 0) {
                ok[j] = true;
                continue;
            }
            bool from_s1 = i > 0 && ok[j] && s1[i - 1] == s3[i + j - 1];
            bool from_s2 = j > 0 && ok[j - 1] && s2[j - 1] == s3[i + j - 1];
            ok[j] = from_s1 || from_s2;
        }
    }
    bool result = ok[n];
    free(ok);
    return result;
}
