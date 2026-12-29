//// h
/*
 * Splits the message into the smallest number b of parts; part a gets the ending "<a/b>". Together with it, all parts have
 * the length limit, only the last one can be shorter. The result is empty if this is impossible. The caller frees it.
 */
StrVec split_message(const char *message, int limit);
//// v1
StrVec split_message(const char *message, int limit) {
    int n = (int)strlen(message);
    for (int parts = 1; parts <= n; parts++) {
        StrVec out = {0};
        int from = 0;
        for (int i = 1; i <= parts; i++) {
            char suffix[32];
            int space = limit - snprintf(suffix, sizeof suffix, "<%d/%d>", i, parts);
            if (space <= 0) {
                strvec_free(&out);
                return (StrVec){0};
            }
            int length = imin(n - from, space);
            StrBuf part = {0};
            sb_mem(&part, message + from, length);
            sb_str(&part, suffix);
            strvec_push(&out, sb_take(&part));
            from += length;
        }
        if (from == n) return out;
        strvec_free(&out);
    }
    return (StrVec){0};
}
//// v2
StrVec split_message(const char *message, int limit) {
    int n = (int)strlen(message), parts = 0, digits = 0; /* digits of all numbers 1 to parts */
    StrVec out = {0};
    for (int space = 0; space < n;) {
        parts++;
        int length = snprintf(NULL, 0, "%d", parts);
        digits += length;
        if (3 + 2 * length >= limit) return out;
        space = parts * (limit - 3 - length) - digits;
    }
    for (int i = 1, from = 0; i <= parts; i++) {
        char suffix[32];
        int length = imin(n - from, limit - snprintf(suffix, sizeof suffix, "<%d/%d>", i, parts));
        StrBuf part = {0};
        sb_mem(&part, message + from, length);
        sb_str(&part, suffix);
        strvec_push(&out, sb_take(&part));
        from += length;
    }
    return out;
}
//// test
TEST(examples) {
    CHECK_STRVEC("[short mess<1/2>,age<2/2>]", split_message("short message", 15));
    CHECK_STRVEC("[thi<1/14>,s i<2/14>,s r<3/14>,eal<4/14>,ly <5/14>,a v<6/14>,ery<7/14>, aw<8/14>,eso<9/14>,me<10/14>,"
                 " m<11/14>,es<12/14>,sa<13/14>,ge<14/14>]",
                 split_message("this is really a very awesome message", 9));
    CHECK_STRVEC("[]", split_message("abc", 5));
    CHECK_STRVEC("[hi<1/1>]", split_message("hi", 7));
}
