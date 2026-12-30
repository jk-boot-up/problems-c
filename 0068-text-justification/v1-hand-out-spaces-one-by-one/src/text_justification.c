#include "text_justification.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static void pad(StrBuf *sb, int spaces) {
    while (spaces-- > 0) sb_char(sb, ' ');
}

StrVec full_justify(char *const *words, int n, int max_width) {
    StrVec lines = {0};
    int *spaces = xcalloc((size_t)n, sizeof *spaces); /* spaces after each word */
    int first = 0, letters = 0;
    for (int i = 0; i <= n; i++) {
        int length = i < n ? (int)strlen(words[i]) : 0, count = i - first;
        if (i < n && letters + count + length <= max_width) { /* the word still fits */
            letters += length;
            continue;
        }
        if (i < n) { /* a full line: deal the spaces out one at a time */
            int gaps = imax(1, count - 1);
            for (int k = 0; k < max_width - letters; k++) spaces[first + k % gaps]++;
        } else { /* the last line is left-justified */
            for (int k = first; k < n - 1; k++) spaces[k] = 1;
            spaces[n - 1] = max_width - letters - (count - 1);
        }
        StrBuf line = {0};
        for (int k = first; k < i; k++) {
            sb_str(&line, words[k]);
            pad(&line, spaces[k]);
        }
        strvec_push(&lines, sb_take(&line));
        first = i;
        letters = length;
    }
    free(spaces);
    return lines;
}
