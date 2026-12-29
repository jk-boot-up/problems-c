//// h
/* Each letter of jewels is a kind of jewel. Returns how many letters of stones are jewels. */
int num_jewels_in_stones(const char *jewels, const char *stones);
//// v1
int num_jewels_in_stones(const char *jewels, const char *stones) {
    int count = 0;
    for (; *stones; stones++) {
        if (strchr(jewels, *stones)) count++;
    }
    return count;
}
//// v2
int num_jewels_in_stones(const char *jewels, const char *stones) {
    bool is_jewel[128] = {0};
    for (; *jewels; jewels++) is_jewel[(int)*jewels] = true;
    int count = 0;
    for (; *stones; stones++) count += is_jewel[(int)*stones];
    return count;
}
//// test
TEST(counts) {
    CHECK_INT(3, num_jewels_in_stones("aA", "aAAbbbb"));
    CHECK_INT(0, num_jewels_in_stones("z", "ZZ"));
}
