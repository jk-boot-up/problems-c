#include "word_ladder_ii.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static bool one_apart(const char *a, const char *b) {
    int different = 0;
    for (; *a; a++, b++) different += *a != *b;
    return different == 1;
}

StrVec find_ladders(const char *begin_word, const char *end_word, char *const *words, int n) {
    size_t length = strlen(begin_word);
    StrVec level = {0}, ladders = {0};
    int *used = xcalloc((size_t)n, sizeof *used); /* the level in which each word was used, or 0 */
    for (int i = 0; i < n; i++) used[i] = strcmp(words[i], begin_word) == 0 ? -1 : 0;
    strvec_push(&level, copy_str(begin_word));
    for (int depth = 1; level.len > 0 && ladders.len == 0; depth++) {
        StrVec next = {0};
        for (int p = 0; p < level.len; p++) {
            const char *path = level.data[p], *last = path + strlen(path) - length;
            for (int i = 0; i < n; i++) {
                if ((used[i] != 0 && used[i] != depth) || !one_apart(last, words[i])) continue;
                used[i] = depth;
                StrBuf longer = {0};
                sb_str(&longer, path);
                sb_char(&longer, ' ');
                sb_str(&longer, words[i]);
                strvec_push(strcmp(words[i], end_word) == 0 ? &ladders : &next, sb_take(&longer));
            }
        }
        strvec_free(&level);
        level = next;
    }
    strvec_free(&level);
    free(used);
    return ladders;
}
