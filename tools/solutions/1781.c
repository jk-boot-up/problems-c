//// h
/*
 * The beauty of a string of small letters is the count of its most frequent letter minus the count of its least frequent
 * one. Returns the sum of the beauty of all substrings.
 */
int beauty_sum(const char *s);
//// v1
static int beauty(const char *s, int from, int to) {
    int count[26] = {0}, most = 0, least = INT_MAX;
    for (int i = from; i <= to; i++) count[s[i] - 'a']++;
    for (int c = 0; c < 26; c++) {
        most = imax(most, count[c]);
        if (count[c] > 0) least = imin(least, count[c]);
    }
    return most - least;
}

int beauty_sum(const char *s) {
    int total = 0;
    for (int i = 0; s[i]; i++) {
        for (int j = i; s[j]; j++) total += beauty(s, i, j);
    }
    return total;
}
//// v2
int beauty_sum(const char *s) {
    int total = 0;
    for (int i = 0; s[i]; i++) {
        int count[26] = {0};
        for (int j = i; s[j]; j++) {
            count[s[j] - 'a']++;
            int most = 0, least = INT_MAX;
            for (int c = 0; c < 26; c++) {
                most = imax(most, count[c]);
                if (count[c] > 0) least = imin(least, count[c]);
            }
            total += most - least;
        }
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(5, beauty_sum("aabcb"));
    CHECK_INT(17, beauty_sum("aabcbaa"));
    CHECK_INT(0, beauty_sum("abc"));
}
