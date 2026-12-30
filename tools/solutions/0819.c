//// h
/*
 * Returns the most frequent word of the text, in small letters, that is not one of the count banned words. All characters
 * except letters separate words. The caller frees the result.
 */
char *most_common_word(const char *paragraph, char *const *banned, int count);
//// v1
static bool is_banned(const char *word, char *const *banned, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(word, banned[i]) == 0) return true;
    }
    return false;
}

char *most_common_word(const char *paragraph, char *const *banned, int count) {
    StrVec words = {0};
    for (const char *at = paragraph; *at;) {
        int length = 0;
        while (isalpha((unsigned char)at[length])) length++;
        if (length == 0) {
            at++;
            continue;
        }
        char *word = copy_mem(at, length);
        for (char *c = word; *c; c++) *c = (char)tolower((unsigned char)*c);
        strvec_push(&words, word);
        at += length;
    }
    const char *best = "";
    int most = 0;
    for (int i = 0; i < words.len; i++) {
        if (is_banned(words.data[i], banned, count)) continue;
        int equal = 0;
        for (int j = 0; j < words.len; j++) equal += strcmp(words.data[i], words.data[j]) == 0;
        if (equal <= most) continue;
        most = equal;
        best = words.data[i];
    }
    char *result = copy_str(best);
    strvec_free(&words);
    return result;
}
//// v2
char *most_common_word(const char *paragraph, char *const *banned, int count) {
    StrMap skip = {0}, seen = {0};
    for (int i = 0; i < count; i++) smap_add(&skip, banned[i]);
    size_t size = strlen(paragraph) + 1;
    char *word = xmalloc(size), *best = xcalloc(size, 1);
    int length = 0;
    long long most = 0;
    for (size_t i = 0; i < size; i++) { /* the '\0' ends the last word */
        unsigned char c = (unsigned char)paragraph[i];
        if (isalpha(c)) {
            word[length++] = (char)tolower(c);
            continue;
        }
        word[length] = '\0';
        if (length > 0 && !smap_has(&skip, word) && ++*smap_at(&seen, word) > most) {
            most = smap_get(&seen, word, 0);
            strcpy(best, word);
        }
        length = 0;
    }
    smap_free(&skip);
    smap_free(&seen);
    free(word);
    return best;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("ball", most_common_word("Bob hit a ball, the hit BALL flew far after it was hit.", STRS("hit")));
    CHECK_STR_FREE("a", most_common_word("a.", NULL, 0));
    CHECK_STR_FREE("b", most_common_word("a, a, a, a, b,b,b,c, c", STRS("a")));
    CHECK_STR_FREE("end", most_common_word("the End", STRS("the")));
}
