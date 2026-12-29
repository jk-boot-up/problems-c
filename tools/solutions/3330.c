//// h
/*
 * While typing the word, one key may have been pressed too long, once at most, and repeated its letter. Returns how many
 * texts could have been meant.
 */
int possible_string_count(const char *word);
//// v1
int possible_string_count(const char *word) {
    StrMap texts = {0};
    smap_add(&texts, word);
    for (int from = 0; word[from]; from++) {
        if (from > 0 && word[from] == word[from - 1]) continue; /* not the start of a group */
        for (int to = from + 1; word[to] == word[from]; to++) {
            char *text = copy_str(word);
            strcpy(text + from, word + to);
            smap_add(&texts, text);
            free(text);
        }
    }
    int count = texts.map.size;
    smap_free(&texts);
    return count;
}
//// v2
int possible_string_count(const char *word) {
    int count = 1;
    for (int i = 1; word[i]; i++) count += word[i] == word[i - 1];
    return count;
}
//// test
TEST(examples) {
    CHECK_INT(5, possible_string_count("abbcccc"));
    CHECK_INT(1, possible_string_count("abcd"));
    CHECK_INT(4, possible_string_count("aaaa"));
}
