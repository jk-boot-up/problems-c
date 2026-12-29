#include "kth_lexicographical.h"

#include "util.h"

int find_kth_number(int n, int k) {
    long long x = 1;
    int steps = k - 1;
    while (steps > 0) {
        long long count = 0; /* numbers up to n that begin with x */
        for (long long from = x, to = x + 1; from <= n; from *= 10, to *= 10) count += lmin(n + 1LL, to) - from;
        if (count <= steps) {
            steps -= (int)count;
            x++;
        } else {
            steps--;
            x *= 10;
        }
    }
    return (int)x;
}
