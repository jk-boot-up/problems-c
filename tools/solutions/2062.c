//// h
/* Returns the number of contiguous parts that consist only of vowels and contain each of a, e, i, o, u. */
int count_vowel_substrings(const char *word);
//// v1
int count_vowel_substrings(const char *word) {
    static const char VOWELS[] = "aeiou";
    int total = 0;
    for (; *word; word++) {
        int mask = 0;
        for (const char *end = word; *end; end++) {
            const char *vowel = strchr(VOWELS, *end);
            if (!vowel) break;
            mask |= 1 << (vowel - VOWELS);
            if (mask == 31) total++;
        }
    }
    return total;
}
//// v2
int count_vowel_substrings(const char *word) {
    static const char VOWELS[] = "aeiou";
    int last[] = {-1, -1, -1, -1, -1}, run_start = 0, total = 0;
    for (int i = 0; word[i]; i++) {
        const char *vowel = strchr(VOWELS, word[i]);
        if (!vowel) {
            run_start = i + 1;
            continue;
        }
        last[vowel - VOWELS] = i;
        int oldest = i;
        for (int v = 0; v < 5; v++) oldest = imin(oldest, last[v]);
        total += imax(0, oldest - run_start + 1);
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(2, count_vowel_substrings("aeiouu"));
    CHECK_INT(0, count_vowel_substrings("unicornarihan"));
    CHECK_INT(7, count_vowel_substrings("cuaieuouac"));
    CHECK_INT(0, count_vowel_substrings("aeio"));
}
