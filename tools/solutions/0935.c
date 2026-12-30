//// h
/*
 * A chess knight starts on any digit of a phone keypad and makes n - 1 moves from digit to digit. Returns how many numbers
 * of length n it can dial, modulo 1,000,000,007.
 */
int knight_dialer(int n);
//// v1
#define MOD 1000000007

/* The digits one move away from each digit; -1 ends the list. */
static const int MOVES[10][4] = {{4, 6, -1}, {6, 8, -1}, {7, 9, -1}, {4, 8, -1}, {0, 3, 9, -1},
                                 {-1},       {0, 1, 7, -1}, {2, 6, -1}, {1, 3, -1}, {2, 4, -1}};

static int count(int (*memo)[10], int digit, int jumps) {
    if (jumps == 0) return 1;
    if (memo[jumps][digit] > 0) return memo[jumps][digit];
    long long sum = 0;
    for (const int *to = MOVES[digit]; *to >= 0; to++) sum += count(memo, *to, jumps - 1);
    return memo[jumps][digit] = (int)(sum % MOD);
}

int knight_dialer(int n) {
    int (*memo)[10] = xcalloc((size_t)n, sizeof *memo); /* memo[jumps][digit]; 0 = not known yet */
    long long total = 0;
    for (int digit = 0; digit < 10; digit++) total += count(memo, digit, n - 1);
    free(memo);
    return (int)(total % MOD);
}
//// v2
#define MOD 1000000007

/* The digits one move away from each digit; -1 ends the list. */
static const int MOVES[10][4] = {{4, 6, -1}, {6, 8, -1}, {7, 9, -1}, {4, 8, -1}, {0, 3, 9, -1},
                                 {-1},       {0, 1, 7, -1}, {2, 6, -1}, {1, 3, -1}, {2, 4, -1}};

int knight_dialer(int n) {
    long long ways[10], next[10], total = 0; /* numbers that end with each digit */
    for (int digit = 0; digit < 10; digit++) ways[digit] = 1;
    for (int step = 1; step < n; step++) {
        for (int digit = 0; digit < 10; digit++) {
            next[digit] = 0;
            for (const int *from = MOVES[digit]; *from >= 0; from++) next[digit] += ways[*from];
            next[digit] %= MOD;
        }
        memcpy(ways, next, sizeof ways);
    }
    for (int digit = 0; digit < 10; digit++) total += ways[digit];
    return (int)(total % MOD);
}
//// test
TEST(examples) {
    CHECK_INT(10, knight_dialer(1));
    CHECK_INT(20, knight_dialer(2));
    CHECK_INT(46, knight_dialer(3));
    CHECK_INT(104, knight_dialer(4));
    CHECK_INT(136006598, knight_dialer(3131));
}
