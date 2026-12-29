//// h
/* Returns whether the sentence of small letters contains every letter from a to z. */
bool check_if_pangram(const char *sentence);
//// v1
bool check_if_pangram(const char *sentence) {
    for (char c = 'a'; c <= 'z'; c++) {
        if (!strchr(sentence, c)) return false;
    }
    return true;
}
//// v2
bool check_if_pangram(const char *sentence) {
    int seen = 0;
    for (; *sentence; sentence++) seen |= 1 << (*sentence - 'a');
    return seen == (1 << 26) - 1;
}
//// sub
`indexOf` stops => `strchr` stops
//// test
TEST(examples) {
    CHECK(check_if_pangram("thequickbrownfoxjumpsoverthelazydog"));
    CHECK(!check_if_pangram("leetcode"));
    CHECK(check_if_pangram("abcdefghijklmnopqrstuvwxyz"));
}
