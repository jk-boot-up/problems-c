//// h
/* Returns how often two neighbouring letters of s need different keys; the case of a letter does not matter. */
int count_key_changes(const char *s);
//// v1
int count_key_changes(const char *s) {
    char *keys = copy_str(s);
    for (char *c = keys; *c; c++) *c = (char)tolower((unsigned char)*c);
    int changes = 0;
    for (int i = 1; keys[i]; i++) changes += keys[i] != keys[i - 1];
    free(keys);
    return changes;
}
//// v2
int count_key_changes(const char *s) {
    int changes = 0;
    for (int i = 1; s[i]; i++) changes += ((s[i] ^ s[i - 1]) & 31) != 0;
    return changes;
}
//// sub
**Library function.** Easy to read and independent of bit patterns. => **Library function.** `tolower` is easy to read and independent of bit patterns.
//// test
TEST(examples) {
    CHECK_INT(2, count_key_changes("aAbBcC"));
    CHECK_INT(0, count_key_changes("AaAaAaaA"));
    CHECK_INT(0, count_key_changes("x"));
}
