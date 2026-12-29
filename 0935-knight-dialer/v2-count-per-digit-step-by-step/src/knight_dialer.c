#include "knight_dialer.h"

#include <string.h>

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
