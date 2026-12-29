#include "prefix_common_array.h"

void find_the_prefix_common_array(const int *A, const int *B, int n, int *out) {
    unsigned long long a = 0, b = 0;
    for (int i = 0; i < n; i++) {
        a |= 1ULL << A[i];
        b |= 1ULL << B[i];
        out[i] = __builtin_popcountll(a & b);
    }
}
