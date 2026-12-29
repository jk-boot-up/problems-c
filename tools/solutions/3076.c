//// h
/*
 * Returns for each word its shortest substring (of several the first one in the alphabet) that no other word contains, or "".
 * The caller frees the result.
 */
StrVec shortest_substrings(char *const *words, int n);
//// v1
static bool is_uncommon(char *const *words, int n, int own, const char *part) {
    for (int i = 0; i < n; i++) {
        if (i != own && strstr(words[i], part)) return false;
    }
    return true;
}

StrVec shortest_substrings(char *const *words, int n) {
    StrVec out = {0};
    for (int w = 0; w < n; w++) {
        int size = (int)strlen(words[w]);
        char *best = copy_str("");
        for (int length = 1; length <= size && !*best; length++) {
            for (int i = 0; i + length <= size; i++) {
                char *part = copy_mem(words[w] + i, length);
                if ((!*best || strcmp(part, best) < 0) && is_uncommon(words, n, w, part)) {
                    char *old = best;
                    best = part;
                    part = old;
                }
                free(part);
            }
        }
        strvec_push(&out, best);
    }
    return out;
}
//// v2
/* Adds 1 for every different substring of the word. */
static void count_substrings(const char *word, StrMap *words_with) {
    StrMap own = {0};
    int size = (int)strlen(word);
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j <= size; j++) {
            char *part = copy_mem(word + i, j - i);
            if (smap_add(&own, part)) ++*smap_at(words_with, part);
            free(part);
        }
    }
    smap_free(&own);
}

static char *shortest(const char *word, const StrMap *words_with) {
    int size = (int)strlen(word);
    char *best = copy_str("");
    for (int length = 1; length <= size && !*best; length++) {
        for (int i = 0; i + length <= size; i++) {
            char *part = copy_mem(word + i, length);
            if (smap_get(words_with, part, 0) == 1 && (!*best || strcmp(part, best) < 0)) {
                char *old = best;
                best = part;
                part = old;
            }
            free(part);
        }
    }
    return best;
}

StrVec shortest_substrings(char *const *words, int n) {
    StrMap words_with = {0}; /* substring -> number of words that contain it */
    StrVec out = {0};
    for (int w = 0; w < n; w++) count_substrings(words[w], &words_with);
    for (int w = 0; w < n; w++) strvec_push(&out, shortest(words[w], &words_with));
    smap_free(&words_with);
    return out;
}
//// sub
ask all other words with `contains`. => search all other words with `strstr`.
//// test
TEST(examples) {
    CHECK_STRVEC("[ab,,ba,]", shortest_substrings(STRS("cab", "ad", "bad", "c")));
    CHECK_STRVEC("[,,abcd]", shortest_substrings(STRS("abc", "bcd", "abcd")));
    CHECK_STRVEC("[aa,b]", shortest_substrings(STRS("aa", "ab")));
}
