//// h
/* Returns the length of the longest part of s in which every letter (a to z) occurs at least k times. */
int longest_substring(const char *s, int k);
//// v1
static int solve(const char *s, int lo, int hi, int k) {
    if (hi - lo < k) return 0;
    int count[26] = {0}, best = 0, start = lo;
    for (int i = lo; i < hi; i++) count[s[i] - 'a']++;
    bool split = false;
    for (int i = lo; i < hi; i++) {
        if (count[s[i] - 'a'] >= k) continue;
        split = true; /* no valid part contains this rare letter */
        best = imax(best, solve(s, start, i, k));
        start = i + 1;
    }
    return split ? imax(best, solve(s, start, hi, k)) : hi - lo;
}

int longest_substring(const char *s, int k) {
    return solve(s, 0, (int)strlen(s), k);
}
//// v2
int longest_substring(const char *s, int k) {
    int best = 0;
    for (int target = 1; target <= 26; target++) { /* number of different letters in the window */
        int count[26] = {0}, distinct = 0, enough = 0;
        for (int lo = 0, hi = 0; s[hi]; hi++) {
            int c = s[hi] - 'a';
            if (count[c]++ == 0) distinct++;
            if (count[c] == k) enough++;
            while (distinct > target) {
                int d = s[lo++] - 'a';
                if (count[d]-- == k) enough--;
                if (count[d] == 0) distinct--;
            }
            if (distinct == target && enough == target) best = imax(best, hi - lo + 1);
        }
    }
    return best;
}
//// test
TEST(longest) {
    CHECK_INT(3, longest_substring("aaabb", 3));
    CHECK_INT(5, longest_substring("ababbc", 2));
    CHECK_INT(0, longest_substring("a", 2));
    CHECK_INT(1, longest_substring("a", 1));
    CHECK_INT(3, longest_substring("bbaaacbd", 3));
    CHECK_INT(0, longest_substring("ababacb", 3));
    CHECK_INT(6, longest_substring("aaabbbcdd", 3));
}
