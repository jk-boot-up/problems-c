#include "reverse_words.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

char *reverse_words(const char *s) {
    char *copy = copy_str(s); /* strtok writes into its input */
    char **words = xmalloc((strlen(s) / 2 + 1) * sizeof *words);
    int n = 0;
    for (char *w = strtok(copy, " "); w; w = strtok(NULL, " ")) words[n++] = w;
    StrBuf sb = {0};
    while (n > 0) {
        sb_str(&sb, words[--n]);
        if (n > 0) sb_char(&sb, ' ');
    }
    free(words);
    free(copy);
    return sb_take(&sb);
}
