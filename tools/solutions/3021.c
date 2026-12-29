//// h
/*
 * Two lanes have x (1 to n) and y (1 to m) flowers; the players take turns to pick one flower, and who picks the last one
 * wins. Returns for how many pairs (x, y) the first player wins.
 */
long long flower_game(int n, int m);
//// v1
long long flower_game(int n, int m) {
    long long wins = 0;
    for (int x = 1; x <= n; x++) {
        for (int y = 1; y <= m; y++) wins += (x + y) % 2;
    }
    return wins;
}
//// v2
long long flower_game(int n, int m) { return (long long)n * m / 2; }
//// test
TEST(examples) {
    CHECK_INT(3, flower_game(3, 2));
    CHECK_INT(0, flower_game(1, 1));
    CHECK_INT(7, flower_game(3, 5));
    CHECK_INT(2000000, flower_game(2000, 2000));
}
