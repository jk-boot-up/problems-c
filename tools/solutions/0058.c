//// h
/* Returns the length of the last word of s; words are separated by spaces. */
int length_of_last_word(const char *s);
//// v1
int length_of_last_word(const char *s) {
    char *copy = copy_str(s); /* strtok writes into the text */
    int length = 0;
    for (const char *word = strtok(copy, " "); word; word = strtok(NULL, " ")) length = (int)strlen(word);
    free(copy);
    return length;
}
//// v2
int length_of_last_word(const char *s) {
    int i = (int)strlen(s) - 1;
    while (i >= 0 && s[i] == ' ') {
        i--;
    }
    int length = 0;
    while (i >= 0 && s[i] != ' ') {
        length++;
        i--;
    }
    return length;
}
//// sub
`trim` removes the spaces at both ends. The last word begins behind the last space; without a space, `split` returns the whole text. => `strtok` returns one word after the other and skips all spaces between them. It writes into the text, so it needs a copy.
O(n)** — all words. => O(n)** — the copy.
//// test
TEST(simple) {
    CHECK_INT(5, length_of_last_word("Hello World"));
}

TEST(trailing_spaces) {
    CHECK_INT(4, length_of_last_word("   fly me   to   the moon  "));
}

TEST(single_word) {
    CHECK_INT(5, length_of_last_word("luffy"));
}
