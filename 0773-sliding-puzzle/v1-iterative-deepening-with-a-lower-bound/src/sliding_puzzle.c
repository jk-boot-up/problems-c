#include "sliding_puzzle.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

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
