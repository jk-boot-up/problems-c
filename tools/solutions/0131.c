//// h
/*
 * Returns every way to cut the non-empty s (lowercase letters) into palindromes. A way is one string with '|' at each cut,
 * such as "aa|b". The caller frees them.
 */
StrVec partition(const char *s);
//// v1
static bool is_palindrome(const char *s, int l, int r) {
    while (l < r) {
        if (s[l++] != s[r--]) return false;
    }
    return true;
}

StrVec partition(const char *s) {
    int gaps = (int)strlen(s) - 1;
    StrVec out = {0};
    for (int cuts = (1 << gaps) - 1; cuts >= 0; cuts--) {
        StrBuf parts = {0};
        bool good = true;
        for (int i = 0, start = 0; i <= gaps && good; i++) {
            sb_char(&parts, s[i]);
            bool cut = i < gaps && (cuts >> (gaps - 1 - i) & 1);
            if (i < gaps && !cut) continue;
            good = is_palindrome(s, start, i);
            start = i + 1;
            if (cut) sb_char(&parts, '|');
        }
        char *text = sb_take(&parts);
        if (good) strvec_push(&out, text);
        else free(text);
    }
    return out;
}
//// v2
static bool is_palindrome(const char *s, int l, int r) {
    while (l < r) {
        if (s[l++] != s[r--]) return false;
    }
    return true;
}

/* path holds the finished parts, len characters of it. */
static void backtrack(const char *s, int n, int start, char *path, int len, StrVec *out) {
    if (start == n) {
        strvec_push(out, copy_mem(path, len));
        return;
    }
    if (start > 0) path[len++] = '|';
    for (int end = start; end < n; end++) {
        path[len + end - start] = s[end];
        if (is_palindrome(s, start, end)) {
            backtrack(s, n, end + 1, path, len + end - start + 1, out);
        }
    }
}

StrVec partition(const char *s) {
    int n = (int)strlen(s);
    StrVec out = {0};
    char *path = xmalloc((size_t)(2 * n));
    backtrack(s, n, 0, path, 0, &out);
    free(path);
    return out;
}
//// test
TEST(aab) {
    CHECK_STRVEC("[a|a|b,aa|b]", partition("aab"));
}

TEST(single) {
    CHECK_STRVEC("[a]", partition("a"));
}

TEST(longer) {
    CHECK_STRVEC("[a|b|b|a,a|bb|a,abba]", partition("abba"));
}
