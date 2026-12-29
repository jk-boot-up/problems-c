#include "reverse_words_iii.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

char *reverse_words(const char *s) {
    char *copy = copy_str(s); /* strtok writes into the text */
    StrBuf out = {0};
    for (const char *word = strtok(copy, " "); word; word = strtok(NULL, " ")) {
        if (out.len > 0) sb_char(&out, ' ');
        for (size_t i = strlen(word); i > 0; i--) sb_char(&out, word[i - 1]);
    }
    free(copy);
    return sb_take(&out);
}
