#include "circular_game_winner.h"

#include <stdlib.h>

#include "alloc.h"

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
