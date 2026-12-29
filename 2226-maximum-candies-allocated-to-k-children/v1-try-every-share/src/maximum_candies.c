#include "maximum_candies.h"

#include "util.h"

int maximum_candies(const int *candies, int n, long long k) {
    int share = 0;
    for (int i = 0; i < n; i++) share = imax(share, candies[i]);
    for (; share > 0; share--) {
        long long children = 0;
        for (int i = 0; i < n; i++) children += candies[i] / share;
        if (children >= k) break;
    }
    return share;
}
