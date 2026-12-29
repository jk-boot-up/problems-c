#include "bounded_array_maximum.h"

#include "util.h"

int max_value(int n, int index, int max_sum) {
    int value = 1, left = index, right = index, rest = max_sum - n;
    while (right - left + 1 < n && rest >= right - left + 1) {
        rest -= right - left + 1;
        value++;
        left = imax(0, left - 1);
        right = imin(n - 1, right + 1);
    }
    return right - left + 1 == n ? value + rest / n : value;
}
