#include "common_characters.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

char *common_chars(char *const *words, int n) {
    char **rest = xmalloc((size_t)n * sizeof *rest); /* copies; a crossed out letter becomes '-' */
    for (int i = 0; i < n; i++) rest[i] = copy_str(words[i]);
    StrBuf out = {0};
    for (const char *c = words[0]; *c; c++) {
        bool everywhere = true;
        for (int i = 0; i < n; i++) {
            char *at = strchr(rest[i], *c);
            if (at) *at = '-';
            else everywhere = false;
        }
        if (everywhere) sb_char(&out, *c);
    }
    for (int i = 0; i < n; i++) free(rest[i]);
    free(rest);
    return sb_take(&out);
}
