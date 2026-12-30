//// h
/* Reverses the order of the letters; all other characters keep their places. The caller frees the result. */
char *reverse_only_letters(const char *s);
//// v1
char *reverse_only_letters(const char *s) {
    char *letters = xmalloc(strlen(s) + 1); /* a stack */
    int size = 0;
    for (const char *c = s; *c; c++) {
        if (isalpha((unsigned char)*c)) letters[size++] = *c;
    }
    StrBuf out = {0};
    for (const char *c = s; *c; c++) sb_char(&out, isalpha((unsigned char)*c) ? letters[--size] : *c);
    free(letters);
    return sb_take(&out);
}
//// v2
char *reverse_only_letters(const char *s) {
    char *text = copy_str(s);
    for (int l = 0, r = (int)strlen(s) - 1; l < r;) {
        if (!isalpha((unsigned char)text[l])) {
            l++;
        } else if (!isalpha((unsigned char)text[r])) {
            r--;
        } else {
            char t = text[l];
            text[l++] = text[r];
            text[r--] = t;
        }
    }
    return text;
}
//// sub
the character array. => the changed copy of the string.
//// test
TEST(examples) {
    CHECK_STR_FREE("dc-ba", reverse_only_letters("ab-cd"));
    CHECK_STR_FREE("j-Ih-gfE-dCba", reverse_only_letters("a-bC-dEf-ghIj"));
    CHECK_STR_FREE("Qedo1ct-eeLg=ntse-T!", reverse_only_letters("Test1ng-Leet=code-Q!"));
    CHECK_STR_FREE("7_28]", reverse_only_letters("7_28]"));
}
