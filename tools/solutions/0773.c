//// h
/*
 * A sliding puzzle has the tiles 1 to 5 and an empty square (0). A move exchanges the empty square with a neighbour. Returns
 * the fewest moves to {{1, 2, 3}, {4, 5, 0}}, or -1.
 */
int sliding_puzzle(int board[2][3]);
//// v1
/* The neighbours of each square, ended by -1. */
static const int NEXT[6][4] = {{1, 3, -1}, {0, 2, 4, -1}, {1, 5, -1}, {0, 4, -1}, {1, 3, 5, -1}, {2, 4, -1}};

/* Tries to solve the board in at most left moves; the last one moved the empty square away from the square from. */
static bool search(int a[6], int zero, int from, int left) {
    int bound = 0; /* moves that are needed at least */
    for (int i = 0; i < 6; i++) {
        if (a[i] > 0) bound += abs(i / 3 - (a[i] - 1) / 3) + abs(i % 3 - (a[i] - 1) % 3);
    }
    if (bound == 0) return true;
    if (bound > left) return false;
    for (const int *to = NEXT[zero]; *to >= 0; to++) {
        if (*to == from) continue;
        swap_int(&a[zero], &a[*to]);
        bool solved = search(a, *to, zero, left - 1);
        swap_int(&a[zero], &a[*to]);
        if (solved) return true;
    }
    return false;
}

int sliding_puzzle(int board[2][3]) {
    int a[6], inversions = 0, zero = 0, limit = 0;
    for (int i = 0; i < 6; i++) {
        a[i] = board[i / 3][i % 3];
        if (a[i] == 0) zero = i;
        for (int j = 0; j < i; j++) inversions += a[i] > 0 && a[j] > a[i];
    }
    if (inversions % 2 == 1) return -1;
    while (!search(a, zero, -1, limit)) limit++;
    return limit;
}
//// v2
int sliding_puzzle(int board[2][3]) {
    static const int NEXT[6][4] = {{1, 3, -1}, {0, 2, 4, -1}, {1, 5, -1}, {0, 4, -1}, {1, 3, 5, -1}, {2, 4, -1}};
    char queue[720][7]; /* boards as texts of six digits */
    int moves[720] = {0}, head = 0, tail = 1, result = -1;
    for (int i = 0; i < 6; i++) queue[0][i] = (char)('0' + board[i / 3][i % 3]);
    queue[0][6] = '\0';
    StrMap seen = {0};
    smap_add(&seen, queue[0]);
    for (; head < tail && result < 0; head++) {
        if (strcmp(queue[head], "123450") == 0) result = moves[head];
        int zero = (int)strcspn(queue[head], "0");
        for (const int *to = NEXT[zero]; *to >= 0; to++) {
            char text[7];
            strcpy(text, queue[head]);
            text[zero] = text[*to];
            text[*to] = '0';
            if (!smap_add(&seen, text)) continue;
            strcpy(queue[tail], text);
            moves[tail++] = moves[head] + 1;
        }
    }
    smap_free(&seen);
    return result;
}
//// test
TEST(examples) {
    int a[][3] = {{1, 2, 3}, {4, 0, 5}}, b[][3] = {{1, 2, 3}, {5, 4, 0}}, c[][3] = {{4, 1, 2}, {5, 0, 3}};
    int d[][3] = {{1, 2, 3}, {4, 5, 0}}, e[][3] = {{3, 2, 4}, {1, 5, 0}};
    CHECK_INT(1, sliding_puzzle(a));
    CHECK_INT(-1, sliding_puzzle(b));
    CHECK_INT(5, sliding_puzzle(c));
    CHECK_INT(0, sliding_puzzle(d));
    CHECK_INT(14, sliding_puzzle(e));
}
