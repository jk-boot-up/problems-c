//// h
/*
 * word consists of vowels. Returns the length of its longest contiguous part that contains all five of them in alphabetical
 * order, or 0.
 */
int longest_beautiful_substring(const char *word);
//// v1
int longest_beautiful_substring(const char *word) {
    int best = 0;
    for (const char *at = word; *at;) {
        if (*at != 'a') {
            at++;
            continue;
        }
        const char *start = at, *vowel = "aeiou";
        for (; *vowel && *at == *vowel; vowel++) {
            while (*at == *vowel) at++;
        }
        if (!*vowel) best = imax(best, (int)(at - start));
    }
    return best;
}
//// v2
int longest_beautiful_substring(const char *word) {
    int best = 0, length = 1, kinds = 1;
    for (int i = 1; word[0] && word[i]; i++) {
        if (word[i] < word[i - 1]) length = kinds = 0;
        length++;
        if (word[i] != word[i - 1]) kinds++;
        if (kinds == 5) best = imax(best, length);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(13, longest_beautiful_substring("aeiaaioaaaaeiiiiouuuooaauuaeiu"));
    CHECK_INT(5, longest_beautiful_substring("aeeeiiiioooauuuaeiou"));
    CHECK_INT(0, longest_beautiful_substring("a"));
    CHECK_INT(0, longest_beautiful_substring("eiou"));
}
