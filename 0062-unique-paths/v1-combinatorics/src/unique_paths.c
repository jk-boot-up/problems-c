#include "unique_paths.h"

#include "util.h"

int unique_paths(int m, int n) {
    long long result = 1;
    int k = imin(m, n) - 1, total = m + n - 2;
    for (int i = 1; i <= k; i++) {
        result = result * (total - k + i) / i;
    }
    return (int)result;
}
