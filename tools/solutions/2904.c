//// h
/*
 * Returns the shortest substring of s (zeros and ones) with exactly k >= 1 ones; of several the alphabetically first one, and
 * "" if there is none. The caller frees the result.
 */
char *shortest_beautiful_substring(const char *s, int k);
//// v1
char *shortest_beautiful_substring(const char *s, int k) {
    int n = (int)strlen(s);
    for (int length = k; length <= n; length++) {
        const char *best = NULL;
        for (int i = 0; i + length <= n; i++) {
            int ones = 0;
            for (int j = i; j < i + length; j++) ones += s[j] == '1';
            if (ones == k && (!best || strncmp(s + i, best, (size_t)length) < 0)) best = s + i;
        }
        if (best) return copy_mem(best, length);
    }
    return copy_str("");
}
//// v2
char *shortest_beautiful_substring(const char *s, int k) {
    const char *best = "";
    int size = INT_MAX;
    for (int l = 0, r = 0, ones = 0; s[r]; r++) {
        ones += s[r] - '0';
        while (ones > k || (l < r && s[l] == '0')) ones -= s[l++] - '0';
        int length = r - l + 1;
        if (ones < k || length > size) continue;
        if (length == size && strncmp(s + l, best, (size_t)length) >= 0) continue;
        best = s + l;
        size = length;
    }
    return size == INT_MAX ? copy_str("") : copy_mem(best, size);
}
//// test
TEST(examples) {
    CHECK_STR_FREE("11001", shortest_beautiful_substring("100011001", 3));
    CHECK_STR_FREE("11", shortest_beautiful_substring("1011", 2));
    CHECK_STR_FREE("", shortest_beautiful_substring("000", 1));
    CHECK_STR_FREE("1", shortest_beautiful_substring("0010", 1));
}
