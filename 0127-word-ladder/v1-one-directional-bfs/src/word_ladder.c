#include "word_ladder.h"

#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

int ladder_length(const char *begin_word, const char *end_word, char *const *word_list, int n) {
    StrMap words = {0}; /* the words we have not reached yet */
    for (int i = 0; i < n; i++) smap_add(&words, word_list[i]);
    StrVec queue = {0};
    int result = 0;
    if (smap_has(&words, end_word)) strvec_push(&queue, copy_str(begin_word));
    for (int head = 0, length = 1; head < queue.len && !result; length++) {
        for (int level_end = queue.len; head < level_end && !result; head++) {
            char *w = queue.data[head];
            if (strcmp(w, end_word) == 0) result = length;
            for (int i = 0; w[i]; i++) {
                char original = w[i];
                for (char c = 'a'; c <= 'z'; c++) {
                    w[i] = c;
                    if (smap_remove(&words, w)) strvec_push(&queue, copy_str(w));
                }
                w[i] = original;
            }
        }
    }
    strvec_free(&queue);
    smap_free(&words);
    return result;
}
