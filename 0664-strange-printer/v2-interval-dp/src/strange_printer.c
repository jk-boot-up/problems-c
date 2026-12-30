#include "strange_printer.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int strange_printer(const char *s) {
    int n = (int)strlen(s);
    int (*turns)[n + 1] = xcalloc((size_t)n + 1, sizeof *turns); /* turns[i][j]: for the letters i to j - 1 */
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j <= n; j++) {
            turns[i][j] = 1 + turns[i + 1][j];
            for (int k = i + 1; k < j; k++) {
                if (s[k] == s[i]) turns[i][j] = imin(turns[i][j], turns[i][k] + turns[k + 1][j]);
            }
        }
    }
    int result = turns[0][n];
    free(turns);
    return result;
}
