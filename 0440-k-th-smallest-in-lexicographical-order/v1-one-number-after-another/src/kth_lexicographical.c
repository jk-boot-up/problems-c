#include "kth_lexicographical.h"

int find_kth_number(int n, int k) {
    long long x = 1;
    for (int i = 1; i < k; i++) {
        if (10 * x <= n) {
            x *= 10;
        } else {
            while (x % 10 == 9 || x == n) x /= 10;
            x++;
        }
    }
    return (int)x;
}
