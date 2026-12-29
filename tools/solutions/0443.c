//// h
/* Replaces each run in the n characters by the letter and, if longer than 1, its length. Returns the new length. */
int compress(char *chars, int n);
//// v1
int compress(char *chars, int n) {
    StrBuf out = {0};
    int run = 0;
    for (int i = 0; i < n; i++) {
        run++;
        if (i + 1 < n && chars[i + 1] == chars[i]) continue;
        sb_char(&out, chars[i]);
        if (run > 1) sb_int(&out, run);
        run = 0;
    }
    int length = out.len;
    memcpy(chars, out.data, (size_t)length);
    free(out.data);
    return length;
}
//// v2
int compress(char *chars, int n) {
    int write = 0;
    for (int read = 0; read < n;) {
        char c = chars[read];
        int start = read;
        while (read < n && chars[read] == c) read++;
        chars[write++] = c;
        if (read - start > 1) {
            char count[12];
            int digits = snprintf(count, sizeof count, "%d", read - start);
            memcpy(chars + write, count, (size_t)digits);
            write += digits;
        }
    }
    return write;
}
//// test
static char *run(const char *s) {
    char *chars = copy_str(s), *shorter = copy_mem(chars, compress(chars, (int)strlen(s)));
    free(chars);
    return shorter;
}

TEST(examples) {
    CHECK_STR_FREE("a2b2c3", run("aabbccc"));
    CHECK_STR_FREE("a", run("a"));
    CHECK_STR_FREE("ab12", run("abbbbbbbbbbbb"));
}
