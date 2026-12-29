//// h
/* Returns whether all letters of the word are capitals, or none, or only the first one. */
bool detect_capital_use(const char *word);
//// v1
bool detect_capital_use(const char *word) {
    if (!word[1]) return true;
    bool upper = isupper((unsigned char)word[1]);
    if (upper && islower((unsigned char)word[0])) return false;
    for (const char *c = word + 2; *c; c++) {
        if ((isupper((unsigned char)*c) != 0) != upper) return false;
    }
    return true;
}
//// v2
bool detect_capital_use(const char *word) {
    int capitals = 0, n = 0;
    for (; word[n]; n++) capitals += isupper((unsigned char)word[n]) != 0;
    return capitals == 0 || capitals == n || (capitals == 1 && isupper((unsigned char)word[0]));
}
//// test
TEST(examples) {
    CHECK(detect_capital_use("USA"));
    CHECK(!detect_capital_use("FlaG"));
    CHECK(detect_capital_use("leetcode"));
    CHECK(detect_capital_use("Google"));
    CHECK(!detect_capital_use("mL"));
}
