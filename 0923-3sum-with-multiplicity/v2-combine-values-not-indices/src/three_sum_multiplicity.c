#include "three_sum_multiplicity.h"

int three_sum_multi(const int *arr, int n, int target) {
    long long count[101] = {0}, total = 0;
    for (int i = 0; i < n; i++) count[arr[i]]++;
    for (int x = 0; x <= 100; x++) {
        for (int y = x; y <= 100; y++) {
            int z = target - x - y;
            if (z < y || z > 100) continue;
            if (x == z) total += count[x] * (count[x] - 1) * (count[x] - 2) / 6;
            else if (x == y) total += count[x] * (count[x] - 1) / 2 * count[z];
            else if (y == z) total += count[x] * (count[y] * (count[y] - 1) / 2);
            else total += count[x] * count[y] * count[z];
        }
    }
    return (int)(total % 1000000007);
}
