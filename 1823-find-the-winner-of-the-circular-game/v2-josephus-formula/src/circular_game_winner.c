#include "circular_game_winner.h"

int find_the_winner(int n, int k) {
    int winner = 0; /* counted from 0, in a circle of one player */
    for (int players = 2; players <= n; players++) winner = (winner + k) % players;
    return winner + 1;
}
