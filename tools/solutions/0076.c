//// h
/* Returns the shortest substring of s that contains every character of t (ASCII), or "". The caller frees it. */
char *min_window(const char *s, const char *t);
//// v1
char *min_window(const char *s, const char *t) {
    int best_start = 0, best_len = INT_MAX;
    for (int start = 0; s[start]; start++) {
        int need[128] = {0};
        for (const char *c = t; *c; c++) need[(int)*c]++;
        int missing = (int)strlen(t);
        for (int end = start; s[end]; end++) {
            if (need[(int)s[end]]-- > 0) missing--;
            if (missing > 0) continue;
            if (end - start + 1 < best_len) {
                best_len = end - start + 1;
                best_start = start;
            }
            break;
        }
    }
    return best_len == INT_MAX ? copy_str("") : copy_mem(s + best_start, best_len);
}
//// v2
char *min_window(const char *s, const char *t) {
    int need[128] = {0};
    for (const char *c = t; *c; c++) need[(int)*c]++;
    int missing = (int)strlen(t), left = 0, best_start = 0, best_len = INT_MAX;
    for (int right = 0; s[right]; right++) {
        if (need[(int)s[right]]-- > 0) missing--;
        while (missing == 0) {
            if (right - left + 1 < best_len) {
                best_len = right - left + 1;
                best_start = left;
            }
            if (++need[(int)s[left++]] > 0) missing++;
        }
    }
    return best_len == INT_MAX ? copy_str("") : copy_mem(s + best_start, best_len);
}
//// test
TEST(finds) {
    CHECK_STR_FREE("BANC", min_window("ADOBECODEBANC", "ABC"));
    CHECK_STR_FREE("a", min_window("a", "a"));
    CHECK_STR_FREE("", min_window("a", "aa"));
    CHECK_STR_FREE("b", min_window("ab", "b"));
    CHECK_STR_FREE("aaa", min_window("aaflslflsldkalskaaa", "aaa"));
}
