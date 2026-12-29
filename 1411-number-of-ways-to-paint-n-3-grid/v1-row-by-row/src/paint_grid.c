#include "paint_grid.h"

int num_of_ways(int n) {
    const int mod = 1000000007;
    long long aba = 6, abc = 6; /* ways whose last row has two or three colors */
    for (int row = 1; row < n; row++) {
        long long next = (3 * aba + 2 * abc) % mod;
        abc = 2 * (aba + abc) % mod;
        aba = next;
    }
    return (int)((aba + abc) % mod);
}
