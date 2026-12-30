#include "knight_dialer.h"

#include <stdlib.h>

#include "alloc.h"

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
