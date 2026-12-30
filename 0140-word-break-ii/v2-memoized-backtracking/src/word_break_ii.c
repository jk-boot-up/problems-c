#include "word_break_ii.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

typedef struct {
    const char *s;
    StrMap words;
    StrVec *memo; /* memo[i]: all sentences for the text from i on */
    bool *known;
} State;

static const StrVec *sentences(State *state, int i) {
    StrVec *out = &state->memo[i];
    if (state->known[i]) return out;
    state->known[i] = true;
    if (!state->s[i]) strvec_push(out, copy_str(""));
    for (int j = i + 1; state->s[j - 1]; j++) {
        char *word = copy_mem(state->s + i, j - i);
        if (smap_has(&state->words, word)) {
            const StrVec *rests = sentences(state, j);
            for (int k = 0; k < rests->len; k++) {
                StrBuf text = {0};
                sb_str(&text, word);
                if (rests->data[k][0]) sb_char(&text, ' ');
                sb_str(&text, rests->data[k]);
                strvec_push(out, sb_take(&text));
            }
        }
        free(word);
        if (!state->s[j]) break;
    }
    return out;
}

StrVec word_break(const char *s, char *const *words, int count) {
    size_t n = strlen(s);
    State state = {.s = s, .memo = xcalloc(n + 1, sizeof(StrVec)), .known = xcalloc(n + 1, sizeof(bool))};
    for (int i = 0; i < count; i++) smap_add(&state.words, words[i]);
    sentences(&state, 0);
    StrVec result = state.memo[0];
    for (size_t i = 1; i <= n; i++) strvec_free(&state.memo[i]);
    smap_free(&state.words);
    free(state.memo);
    free(state.known);
    return result;
}
