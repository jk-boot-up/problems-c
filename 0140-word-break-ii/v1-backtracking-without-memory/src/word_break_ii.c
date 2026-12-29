#include "word_break_ii.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

/* sentence holds the words so far, each followed by a space. */
static void split(const char *s, const StrMap *words, StrBuf *sentence, StrVec *out) {
    if (!*s) {
        strvec_push(out, copy_mem(sentence->data, sentence->len - 1)); /* without the last space */
        return;
    }
    for (int length = 1; s[length - 1]; length++) {
        char *word = copy_mem(s, length);
        if (smap_has(words, word)) {
            int before = sentence->len;
            sb_str(sentence, word);
            sb_char(sentence, ' ');
            split(s + length, words, sentence, out);
            sentence->len = before; /* take the word back */
        }
        free(word);
    }
}

StrVec word_break(const char *s, char *const *words, int count) {
    StrMap set = {0};
    StrBuf sentence = {0};
    StrVec out = {0};
    for (int i = 0; i < count; i++) smap_add(&set, words[i]);
    split(s, &set, &sentence, &out);
    smap_free(&set);
    free(sentence.data);
    return out;
}
