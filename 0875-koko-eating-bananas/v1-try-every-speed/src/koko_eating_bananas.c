#include "koko_eating_bananas.h"

static long long hours(const int *piles, int n, int speed) {
    long long hours = 0;
    for (int i = 0; i < n; i++) hours += (piles[i] - 1) / speed + 1;
    return hours;
}

int min_eating_speed(const int *piles, int n, int h) {
    int speed = 1;
    while (hours(piles, n, speed) > h) speed++;
    return speed;
}
