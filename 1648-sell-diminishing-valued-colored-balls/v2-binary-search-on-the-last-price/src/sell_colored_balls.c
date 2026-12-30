#include "sell_colored_balls.h"

#include "util.h"

#define MOD 1000000007LL

int max_profit(const int *inventory, int n, int orders) {
    long long lo = 1, hi = 1; /* search the lowest price down to which all balls can be sold */
    for (int i = 0; i < n; i++) hi = lmax(hi, inventory[i] + 1LL);
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2, count = 0;
        for (int i = 0; i < n; i++) count += lmax(0, inventory[i] - mid + 1);
        if (count <= orders) hi = mid; else lo = mid + 1;
    }
    long long total = 0, left = orders;
    for (int i = 0; i < n; i++) {
        long long x = inventory[i];
        if (x < lo) continue;
        left -= x - lo + 1;
        total = (total + (x + lo) * (x - lo + 1) / 2) % MOD;
    }
    return (int)((total + left * (lo - 1)) % MOD); /* the rest costs one less */
}
