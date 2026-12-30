//// h
/*
 * Returns a hint such as "1A3B": the number of digits of guess at the right place, and of those that occur in secret at
 * another place. The caller frees it.
 */
char *get_hint(const char *secret, const char *guess);
//// v1
char *get_hint(const char *secret, const char *guess) {
    int n = (int)strlen(secret), bulls = 0, cows = 0;
    bool *used = xcalloc((size_t)n, sizeof *used);
    for (int i = 0; i < n; i++) {
        used[i] = secret[i] == guess[i];
        bulls += used[i];
    }
    for (int i = 0; i < n; i++) {
        if (secret[i] == guess[i]) continue;
        int j = 0;
        while (j < n && (used[j] || secret[j] != guess[i])) j++;
        if (j == n) continue;
        used[j] = true;
        cows++;
    }
    free(used);
    char hint[32];
    snprintf(hint, sizeof hint, "%dA%dB", bulls, cows);
    return copy_str(hint);
}
//// v2
char *get_hint(const char *secret, const char *guess) {
    int bulls = 0, cows = 0, tally[10] = {0}; /* above 0: open digits of secret; below 0: open digits of guess */
    for (; *secret; secret++, guess++) {
        if (*secret == *guess) {
            bulls++;
            continue;
        }
        if (tally[*secret - '0']++ < 0) cows++;
        if (tally[*guess - '0']-- > 0) cows++;
    }
    char hint[32];
    snprintf(hint, sizeof hint, "%dA%dB", bulls, cows);
    return copy_str(hint);
}
//// test
TEST(hints) {
    CHECK_STR_FREE("1A3B", get_hint("1807", "7810"));
    CHECK_STR_FREE("1A1B", get_hint("1123", "0111"));
    CHECK_STR_FREE("0A0B", get_hint("1", "0"));
    CHECK_STR_FREE("1A0B", get_hint("1", "1"));
    CHECK_STR_FREE("0A4B", get_hint("1122", "2211"));
    CHECK_STR_FREE("3A0B", get_hint("1122", "1222"));
}
