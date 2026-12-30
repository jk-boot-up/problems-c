//// h
/* Returns all sentences that result from setting spaces into s so that every word is one of the count words. */
StrVec word_break(const char *s, char *const *words, int count);
//// v1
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
//// v2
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
//// sub
Cache results per index in a `HashMap`. => Cache the results per index in an array.
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[cat sand dog,cats and dog]", word_break("catsanddog", STRS("cat", "cats", "and", "sand", "dog")));
    CHECK_STRVEC_ANY("[pine apple pen apple,pine applepen apple,pineapple pen apple]",
                     word_break("pineapplepenapple", STRS("apple", "pen", "applepen", "pine", "pineapple")));
    CHECK_STRVEC("[]", word_break("catsandog", STRS("cats", "dog", "sand", "and", "cat")));
}
