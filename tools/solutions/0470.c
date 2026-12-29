//// h
/* Returns a random number from 1 to 10, each equally likely. rand7 does the same for 1 to 7 and is the only source used. */
int rand10(int (*rand7)(void));
//// v1
int rand10(int (*rand7)(void)) {
    int coin, five;
    do coin = rand7(); while (coin == 7);
    do five = rand7(); while (five > 5);
    return coin % 2 == 0 ? five + 5 : five;
}
//// v2
int rand10(int (*rand7)(void)) {
    int x;
    do {
        x = 7 * (rand7() - 1);
        x += rand7();
    } while (x > 40);
    return x % 10 + 1;
}
//// test
static int rand7(void) {
    static unsigned seed = 42;
    seed = seed * 1103515245u + 12345u;
    return (int)(seed / 65536 % 7) + 1;
}

TEST(all_equally_likely) {
    int count[11] = {0};
    for (int i = 0; i < 100000; i++) {
        int x = rand10(rand7);
        CHECK(1 <= x && x <= 10);
        count[x]++;
    }
    for (int x = 1; x <= 10; x++) CHECK(abs(count[x] - 10000) < 800);
}
