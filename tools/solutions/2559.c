//// h
/*
 * Writes to answer[i], for each of the count queries {from, to}, how many of the words from to to start and end with a
 * vowel.
 */
void vowel_strings(char *const *words, int n, int (*queries)[2], int count, int *answer);
//// v1
static bool is_vowel(char c) { return strchr("aeiou", c) != NULL; }

void vowel_strings(char *const *words, int n, int (*queries)[2], int count, int *answer) {
    (void)n;
    for (int q = 0; q < count; q++) {
        answer[q] = 0;
        for (int i = queries[q][0]; i <= queries[q][1]; i++) {
            answer[q] += is_vowel(words[i][0]) && is_vowel(words[i][strlen(words[i]) - 1]);
        }
    }
}
//// v2
static bool is_vowel(char c) { return strchr("aeiou", c) != NULL; }

void vowel_strings(char *const *words, int n, int (*queries)[2], int count, int *answer) {
    int *good = xcalloc((size_t)n + 1, sizeof *good); /* good[i]: matching words among the first i */
    for (int i = 0; i < n; i++) {
        good[i + 1] = good[i] + (is_vowel(words[i][0]) && is_vowel(words[i][strlen(words[i]) - 1]));
    }
    for (int q = 0; q < count; q++) answer[q] = good[queries[q][1] + 1] - good[queries[q][0]];
    free(good);
}
//// test
TEST(examples) {
    int answer[3];
    vowel_strings(STRS("aba", "bcb", "ece", "aa", "e"), ROWS(2, {0, 2}, {1, 4}, {1, 1}), answer);
    CHECK_ARR(answer, 3, 2, 3, 0);
    vowel_strings(STRS("a", "e", "i"), ROWS(2, {0, 2}, {0, 1}, {2, 2}), answer);
    CHECK_ARR(answer, 3, 3, 2, 1);
}
