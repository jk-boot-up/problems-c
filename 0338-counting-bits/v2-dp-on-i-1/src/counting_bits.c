#include "counting_bits.h"

#include "vec.h"

Vec count_bits(int n) {
    Vec ans = {0};
    vec_push(&ans, 0);
    for (int i = 1; i <= n; i++) vec_push(&ans, ans.data[i >> 1] + (i & 1));
    return ans;
}
