#include "multiplication_table.h"

#include "util.h"

int find_kth_number(int m, int n, int k) {
    int lo = 1, hi = m * n;
    while (lo < hi) {
        int v = lo + (hi - lo) / 2, count = 0; /* entries up to v */
        for (int i = 1; i <= m; i++) count += imin(v / i, n);
        if (count >= k) hi = v; else lo = v + 1;
    }
    return lo;
}
