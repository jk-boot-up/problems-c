//// h
/* Returns whether word has at least 3 characters, only letters and digits, at least one vowel and at least one consonant. */
bool is_valid(const char *word);
//// v1
#define VOWELS "aeiouAEIOU"
#define CONSONANTS "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ"

bool is_valid(const char *word) {
    size_t n = strlen(word);
    return n >= 3 && strspn(word, "0123456789" VOWELS CONSONANTS) == n && strpbrk(word, VOWELS) && strpbrk(word, CONSONANTS);
}
//// v2
bool is_valid(const char *word) {
    if (strlen(word) < 3) return false;
    bool vowel = false, consonant = false;
    for (; *word; word++) {
        if (strchr("aeiouAEIOU", *word)) vowel = true;
        else if (isalpha((unsigned char)*word)) consonant = true;
        else if (!isdigit((unsigned char)*word)) return false;
    }
    return vowel && consonant;
}
//// sub
Test three patterns. => Test the three rules.
Regular expressions => Sets of characters
Express every rule as a pattern. => Express every rule as a set of characters.
**One pattern per rule.** The word must match `[a-zA-Z0-9]{3,}`, contain a vowel, and contain a letter that is no vowel. => **One set per rule.** The word must have at least 3 characters and consist of letters and digits only (`strspn`), contain a vowel, and contain a letter that is no vowel (both `strpbrk`).
the patterns are matched in a few linear passes => a few linear passes
//// test
TEST(examples) {
    CHECK(is_valid("234Adas"));
    CHECK(!is_valid("b3"));
    CHECK(!is_valid("a3$e"));
    CHECK(!is_valid("aei"));
    CHECK(!is_valid("123"));
    CHECK(is_valid("UuE6b"));
}
