//// h
/*
 * s consists of the digits 0 to 4. Returns the largest difference count(a) - count(b) in a substring of at least k digits,
 * where a occurs an odd number of times and b an even number of times, but at least twice; there is always one.
 */
int max_difference(const char *s, int k);
//// v1
int max_difference(const char *s, int k) {
    int best = INT_MIN;
    for (int i = 0; s[i]; i++) {
        int count[5] = {0};
        for (int j = i; s[j]; j++) {
            count[s[j] - '0']++;
            if (j - i + 1 < k) continue;
            int odd = 0, even = INT_MAX;
            for (int c = 0; c < 5; c++) {
                if (count[c] % 2 == 1) odd = imax(odd, count[c]);
                else if (count[c] > 0) even = imin(even, count[c]);
            }
            if (odd > 0 && even < INT_MAX) best = imax(best, odd - even);
        }
    }
    return best;
}
//// v2
/* Returns the largest difference for this pair of digits, or INT_MIN. */
static int difference(const char *s, int k, char a, char b) {
    enum { NONE = INT_MAX / 2 };
    int min[4] = {NONE, NONE, NONE, NONE}, best = INT_MIN; /* min: smallest start by the parity of both counts */
    int end_a = 0, end_b = 0, start_a = 0, start_b = 0;
    for (int end = 1, start = 0; s[end - 1]; end++) {
        end_a += s[end - 1] == a;
        end_b += s[end - 1] == b;
        for (; end - start >= k && end_b > start_b; start++) {
            int parity = start_a % 2 * 2 + start_b % 2;
            min[parity] = imin(min[parity], start_a - start_b);
            start_a += s[start] == a;
            start_b += s[start] == b;
        }
        int fitting = min[(end_a + 1) % 2 * 2 + end_b % 2];
        if (fitting != NONE) best = imax(best, end_a - end_b - fitting);
    }
    return best;
}

int max_difference(const char *s, int k) {
    int best = INT_MIN;
    for (char a = '0'; a <= '4'; a++) {
        for (char b = '0'; b <= '4'; b++) {
            if (a != b) best = imax(best, difference(s, k, a, b));
        }
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(-1, max_difference("12233", 4));
    CHECK_INT(1, max_difference("1122211", 3));
    CHECK_INT(-1, max_difference("110", 3));
    CHECK_INT(1, max_difference("0012031220143", 5));
}
