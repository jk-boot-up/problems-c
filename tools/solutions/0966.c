//// h
/*
 * Looks up each of the count queries in the list of n words: first exactly, then without regard to small and capital letters,
 * then also with any vowels exchanged; the first word that fits wins. Writes a pointer to the word, or to "", to out for each
 * query. The strings still belong to the list.
 */
void spellchecker(char *const *wordlist, int n, char *const *queries, int count, const char **out);
//// v1
static bool is_vowel(int c) { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; }

/* Returns whether both words are equal without regard to the case, and if any_vowel is true, up to exchanged vowels. */
static bool similar(const char *a, const char *b, bool any_vowel) {
    for (; *a && *b; a++, b++) {
        int x = tolower((unsigned char)*a), y = tolower((unsigned char)*b);
        if (x != y && !(any_vowel && is_vowel(x) && is_vowel(y))) return false;
    }
    return !*a && !*b;
}

void spellchecker(char *const *wordlist, int n, char *const *queries, int count, const char **out) {
    for (int i = 0; i < count; i++) {
        const char *q = queries[i], *exact = NULL, *lower = NULL, *masked = NULL;
        for (int w = 0; w < n && !exact; w++) {
            const char *word = wordlist[w];
            if (strcmp(word, q) == 0) exact = word;
            if (!lower && similar(word, q, false)) lower = word;
            if (!masked && similar(word, q, true)) masked = word;
        }
        out[i] = exact ? exact : lower ? lower : masked ? masked : "";
    }
}
//// v2
/* Returns the word in small letters, with '*' for every vowel if mask is true. The caller frees it. */
static char *normal_form(const char *word, bool mask) {
    char *out = copy_str(word);
    for (char *c = out; *c; c++) {
        *c = (char)tolower((unsigned char)*c);
        if (mask && strchr("aeiou", *c)) *c = '*';
    }
    return out;
}

void spellchecker(char *const *wordlist, int n, char *const *queries, int count, const char **out) {
    StrMap exact = {0}, lower = {0}, masked = {0}; /* word or normal form -> index of the first word with it */
    for (int w = n - 1; w >= 0; w--) {
        char *small = normal_form(wordlist[w], false), *mask = normal_form(wordlist[w], true);
        smap_put(&exact, wordlist[w], w);
        smap_put(&lower, small, w);
        smap_put(&masked, mask, w);
        free(small);
        free(mask);
    }
    for (int i = 0; i < count; i++) {
        char *small = normal_form(queries[i], false), *mask = normal_form(queries[i], true);
        long long w = smap_get(&exact, queries[i], smap_get(&lower, small, smap_get(&masked, mask, -1)));
        out[i] = w < 0 ? "" : wordlist[w];
        free(small);
        free(mask);
    }
    smap_free(&exact);
    smap_free(&lower);
    smap_free(&masked);
}
//// sub
Store the first word for each normal form with `putIfAbsent`. => Store the first word for each normal form; going through the list from the end, earlier words replace later ones.
one set and two maps. => three maps.
//// test
TEST(examples) {
    const char *expected[] = {"kite", "KiTe", "KiTe", "Hare", "hare", "", "", "KiTe", "", "KiTe"}, *out[10];
    spellchecker(STRS("KiTe", "kite", "hare", "Hare"),
                 STRS("kite", "Kite", "KiTe", "Hare", "HARE", "Hear", "hear", "keti", "keet", "keto"), out);
    for (int i = 0; i < 10; i++) CHECK_STR(expected[i], out[i]);
    spellchecker(STRS("yellow"), STRS("YellOw"), out);
    CHECK_STR("yellow", out[0]);
}
