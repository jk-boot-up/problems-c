//// h
/*
 * Alice may remove an A between two A's, Bob a B between two B's; they take turns, and who cannot move loses. Returns
 * whether Alice, who starts, wins.
 */
bool winner_of_game(const char *colors);
//// v1
bool winner_of_game(const char *colors) {
    char *line = copy_str(colors), *at;
    bool alice = true;
    while ((at = strstr(line, alice ? "AAA" : "BBB"))) {
        memmove(at, at + 1, strlen(at)); /* one of three equal pieces; the '\0' moves, too */
        alice = !alice;
    }
    free(line);
    return !alice;
}
//// v2
bool winner_of_game(const char *colors) {
    int difference = 0; /* moves of Alice minus moves of Bob */
    for (const char *c = colors; c[0] && c[1] && c[2]; c++) {
        if (c[0] == c[1] && c[1] == c[2]) difference += c[0] == 'A' ? 1 : -1;
    }
    return difference > 0;
}
//// test
TEST(examples) {
    CHECK(winner_of_game("AAABABB"));
    CHECK(!winner_of_game("AA"));
    CHECK(!winner_of_game("ABBBBBBBAAA"));
    CHECK(!winner_of_game("AAABBB"));
    CHECK(winner_of_game("AAAAABBB"));
}
