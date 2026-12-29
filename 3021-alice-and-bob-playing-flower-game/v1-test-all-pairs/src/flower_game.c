#include "flower_game.h"

long long flower_game(int n, int m) {
    long long wins = 0;
    for (int x = 1; x <= n; x++) {
        for (int y = 1; y <= m; y++) wins += (x + y) % 2;
    }
    return wins;
}
