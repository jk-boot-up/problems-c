//// h
/* board[r][c] is the square a snake or ladder leads to, or -1. Returns the fewest throws to the last square, or -1. */
int snakes_and_ladders(int n, int board[n][n]);
//// v1
int snakes_and_ladders(int n, int board[n][n]) {
    int goal = n * n, unknown = goal + 1;
    int *throws_to = xmalloc((size_t)(goal + 1) * sizeof *throws_to);
    for (int s = 0; s <= goal; s++) throws_to[s] = unknown;
    throws_to[1] = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int square = 1; square < goal; square++) {
            if (throws_to[square] == unknown) continue;
            for (int next = square + 1; next <= imin(square + 6, goal); next++) {
                int row = (next - 1) / n, column = (next - 1) % n;
                int jump = board[n - 1 - row][row % 2 == 0 ? column : n - 1 - column];
                int end = jump > 0 ? jump : next;
                if (throws_to[square] + 1 >= throws_to[end]) continue;
                throws_to[end] = throws_to[square] + 1;
                changed = true;
            }
        }
    }
    int result = throws_to[goal] == unknown ? -1 : throws_to[goal];
    free(throws_to);
    return result;
}
//// v2
int snakes_and_ladders(int n, int board[n][n]) {
    int target = n * n, head = 0, tail = 0;
    int *dist = xmalloc((size_t)(target + 1) * sizeof *dist), *queue = xmalloc((size_t)target * sizeof *queue);
    for (int s = 0; s <= target; s++) dist[s] = -1;
    dist[1] = 0;
    queue[tail++] = 1;
    while (head < tail && dist[target] < 0) {
        int s = queue[head++];
        for (int next = s + 1; next <= imin(s + 6, target); next++) {
            int row = (next - 1) / n, column = (next - 1) % n; /* rows count from the bottom */
            int jump = board[n - 1 - row][row % 2 == 0 ? column : n - 1 - column];
            int dest = jump == -1 ? next : jump;
            if (dist[dest] == -1) {
                dist[dest] = dist[s] + 1;
                queue[tail++] = dest;
            }
        }
    }
    int result = dist[target];
    free(dist);
    free(queue);
    return result;
}
//// test
TEST(example) {
    int board[][6] = {
        {-1, -1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1, -1}, {-1, -1, -1, -1, -1, -1},
        {-1, 35, -1, -1, 13, -1}, {-1, -1, -1, -1, -1, -1}, {-1, 15, -1, -1, -1, -1}};
    CHECK_INT(4, snakes_and_ladders(6, board));
}

TEST(small) {
    int board[][2] = {{-1, -1}, {-1, 3}};
    CHECK_INT(1, snakes_and_ladders(2, board));
}

TEST(plain_board) {
    int board[][3] = {{-1, -1, -1}, {-1, -1, -1}, {-1, -1, -1}};
    CHECK_INT(2, snakes_and_ladders(3, board));
}
