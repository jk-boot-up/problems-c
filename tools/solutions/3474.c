//// h
/*
 * Returns the smallest word of n + m - 1 small letters (n and m are the lengths of str1 and str2) in which the part of
 * length m from index i on equals str2 exactly where str1[i] is 'T', not 'F'. Returns "" if there is none. The caller frees
 * the result.
 */
char *generate_string(const char *str1, const char *str2);
//// v1
/* Completes the word, which has place letters; n and m are the lengths of both strings. */
static bool extend(char *word, int place, const char *str1, int n, const char *str2, int m) {
    if (place >= m && (memcmp(word + place - m, str2, (size_t)m) == 0) != (str1[place - m] == 'T')) return false;
    if (place == n + m - 1) return true;
    int letters = 3; /* one bit per letter: a, b and the forced ones */
    for (int i = imax(0, place - m + 1); i <= imin(place, n - 1); i++) {
        if (str1[i] == 'T') letters |= 1 << (str2[place - i] - 'a');
    }
    for (int c = 0; c < 26; c++) {
        if ((letters >> c & 1) == 0) continue;
        word[place] = (char)('a' + c);
        if (extend(word, place + 1, str1, n, str2, m)) return true;
    }
    return false;
}

char *generate_string(const char *str1, const char *str2) {
    int n = (int)strlen(str1), m = (int)strlen(str2);
    char *word = xcalloc((size_t)(n + m), 1);
    if (!extend(word, 0, str1, n, str2, m)) word[0] = '\0';
    return word;
}
//// v2
/* Writes the word and returns whether it is possible; all places are 0 at the beginning. */
static bool generate(char *word, bool *is_free, const char *str1, int n, const char *str2, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m && str1[i] == 'T'; j++) {
            if (word[i + j] && word[i + j] != str2[j]) return false;
            word[i + j] = str2[j];
        }
    }
    for (int i = 0; i < n + m - 1; i++) {
        is_free[i] = !word[i];
        if (is_free[i]) word[i] = 'a';
    }
    for (int i = 0; i < n; i++) {
        if (str1[i] == 'T' || memcmp(word + i, str2, (size_t)m) != 0) continue;
        int j = i + m - 1;
        while (j >= i && !is_free[j]) j--;
        if (j < i) return false;
        word[j] = 'b';
        is_free[j] = false;
    }
    return true;
}

char *generate_string(const char *str1, const char *str2) {
    int n = (int)strlen(str1), m = (int)strlen(str2);
    char *word = xcalloc((size_t)(n + m), 1);
    bool *is_free = xcalloc((size_t)(n + m), sizeof *is_free);
    if (!generate(word, is_free, str1, n, str2, m)) word[0] = '\0';
    free(is_free);
    return word;
}
//// test
TEST(examples) {
    CHECK_STR_FREE("ababa", generate_string("TFTF", "ab"));
    CHECK_STR_FREE("", generate_string("TFTF", "abc"));
    CHECK_STR_FREE("a", generate_string("F", "d"));
    CHECK_STR_FREE("bb", generate_string("FF", "a"));
    CHECK_STR_FREE("baaba", generate_string("FTFF", "aa"));
}
