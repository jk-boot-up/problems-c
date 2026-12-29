#include "distribute_candies.h"

#include "util.h"

long long distribute_candies(int n, int limit) {
    long long total = 0;
    for (int first = 0; first <= imin(n, limit); first++) {
        int rest = n - first;
        total += imax(0, imin(rest, limit) - imax(0, rest - limit) + 1);
    }
    return total;
}
