#include "replace_non_coprimes.h"

#include <stdlib.h>
#include <string.h>

#include "vec.h"

static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }

Vec replace_non_coprimes(const int *nums, int n) {
    Vec list = vec_copy(nums, n);
    for (int i = 0; i + 1 < list.len; i++) {
        int divisor = gcd(list.data[i], list.data[i + 1]);
        if (divisor == 1) continue;
        list.data[i] = list.data[i] / divisor * list.data[i + 1];
        list.len--;
        memmove(list.data + i + 1, list.data + i + 2, (size_t)(list.len - i - 1) * sizeof *list.data);
        i = -1; /* start again */
    }
    return list;
}
