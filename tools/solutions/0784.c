//// h
/* Returns all strings, in any order, that come from s by choosing a small or capital letter for each letter. */
StrVec letter_case_permutation(const char *s);
//// v1
StrVec letter_case_permutation(const char *s) {
    StrVec out = {0};
    strvec_push(&out, copy_str(""));
    for (; *s; s++) {
        unsigned char c = (unsigned char)*s;
        char ends[] = {(char)tolower(c), (char)toupper(c)};
        StrVec next = {0};
        for (int i = 0; i < out.len; i++) {
            for (int k = 0; k < (isalpha(c) ? 2 : 1); k++) {
                StrBuf text = {0};
                sb_str(&text, out.data[i]);
                sb_char(&text, ends[k]);
                strvec_push(&next, sb_take(&text));
            }
        }
        strvec_free(&out);
        out = next;
    }
    return out;
}
//// v2
static void build(char *text, int i, StrVec *out) {
    if (!text[i]) {
        strvec_push(out, copy_str(text));
        return;
    }
    build(text, i + 1, out);
    if (!isalpha((unsigned char)text[i])) return;
    text[i] ^= 32; /* the other case */
    build(text, i + 1, out);
    text[i] ^= 32;
}

StrVec letter_case_permutation(const char *s) {
    char *text = copy_str(s);
    StrVec out = {0};
    build(text, 0, &out);
    free(text);
    return out;
}
//// test
TEST(examples) {
    CHECK_STRVEC_ANY("[A1B2,A1b2,a1B2,a1b2]", letter_case_permutation("a1b2"));
    CHECK_STRVEC_ANY("[3Z4,3z4]", letter_case_permutation("3z4"));
    CHECK_STRVEC_ANY("[12]", letter_case_permutation("12"));
    CHECK_STRVEC_ANY("[C,c]", letter_case_permutation("C"));
}
