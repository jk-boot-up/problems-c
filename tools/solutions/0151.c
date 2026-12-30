//// h
/* Returns the words of s in reverse order, joined by single spaces. The caller frees it. */
char *reverse_words(const char *s);
//// v1
char *reverse_words(const char *s) {
    char *copy = copy_str(s); /* strtok writes into its input */
    char **words = xmalloc((strlen(s) / 2 + 1) * sizeof *words);
    int n = 0;
    for (char *w = strtok(copy, " "); w; w = strtok(NULL, " ")) words[n++] = w;
    StrBuf sb = {0};
    while (n > 0) {
        sb_str(&sb, words[--n]);
        if (n > 0) sb_char(&sb, ' ');
    }
    free(words);
    free(copy);
    return sb_take(&sb);
}
//// v2
char *reverse_words(const char *s) {
    StrBuf sb = {0};
    int i = (int)strlen(s) - 1;
    while (i >= 0) {
        while (i >= 0 && s[i] == ' ') {
            i--;
        }
        if (i < 0) {
            break;
        }
        int end = i;
        while (i >= 0 && s[i] != ' ') {
            i--;
        }
        if (sb.len > 0) {
            sb_char(&sb, ' ');
        }
        sb_mem(&sb, s + i + 1, end - i);
    }
    return sb_take(&sb);
}
//// sub
`s.trim().split("\\s+")` gives the words; reverse the list; `String.join(" ", words)`. => `strtok(copy, " ")` gives the words one by one; append them to a string buffer from last to first.
//// test
TEST(simple) {
    CHECK_STR_FREE("blue is sky the", reverse_words("the sky is blue"));
}

TEST(trims_outer_spaces) {
    CHECK_STR_FREE("world hello", reverse_words("  hello world  "));
}

TEST(collapses_inner_spaces) {
    CHECK_STR_FREE("example good a", reverse_words("a good   example"));
}
