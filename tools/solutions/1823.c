//// h
/* The n players 1 to n sit in a circle; again and again, the k-th one from the current place leaves. Returns the last one. */
int find_the_winner(int n, int k);
//// v1
int find_the_winner(int n, int k) {
    int *circle = xmalloc((size_t)n * sizeof *circle), head = 0; /* a queue in a ring */
    for (int i = 0; i < n; i++) circle[i] = i + 1;
    for (int size = n; size > 1; size--) {
        for (int i = 1; i < k; i++) {
            circle[(head + size) % n] = circle[head]; /* to the end of the queue */
            head = (head + 1) % n;
        }
        head = (head + 1) % n;
    }
    int winner = circle[head];
    free(circle);
    return winner;
}
//// v2
int find_the_winner(int n, int k) {
    int winner = 0; /* counted from 0, in a circle of one player */
    for (int players = 2; players <= n; players++) winner = (winner + k) % players;
    return winner + 1;
}
//// test
TEST(examples) {
    CHECK_INT(3, find_the_winner(5, 2));
    CHECK_INT(1, find_the_winner(6, 5));
    CHECK_INT(1, find_the_winner(1, 1));
    CHECK_INT(7, find_the_winner(7, 1));
}
