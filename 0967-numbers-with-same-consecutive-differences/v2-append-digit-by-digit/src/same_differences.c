#include "same_differences.h"

#include "vec.h"

static void extend(int number, int left, int k, Vec *out) {
    if (left == 0) {
        vec_push(out, number);
        return;
    }
    int last = number % 10;
    if (last >= k) extend(10 * number + last - k, left - 1, k, out);
    if (k > 0 && last + k <= 9) extend(10 * number + last + k, left - 1, k, out);
}

Vec nums_same_consec_diff(int n, int k) {
    Vec out = {0};
    for (int first = 1; first <= 9; first++) extend(first, n - 1, k, &out);
    return out;
}
