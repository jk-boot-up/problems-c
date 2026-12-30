#include "interleaving_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool is_interleave(const char *s1, const char *s2, const char *s3) {
    int m = (int)strlen(s1), n = (int)strlen(s2);
    if (m + n != (int)strlen(s3)) return false;
    bool (*ok)[n + 1] = xcalloc((size_t)m + 1, sizeof *ok); /* ok[i][j]: the first i and j letters make i + j of s3 */
    ok[0][0] = true;
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i > 0 && ok[i - 1][j] && s1[i - 1] == s3[i + j - 1]) ok[i][j] = true;
            if (j > 0 && ok[i][j - 1] && s2[j - 1] == s3[i + j - 1]) ok[i][j] = true;
        }
    }
    bool result = ok[m][n];
    free(ok);
    return result;
}
