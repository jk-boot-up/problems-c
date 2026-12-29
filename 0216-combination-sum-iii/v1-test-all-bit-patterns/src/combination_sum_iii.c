#include "combination_sum_iii.h"

#include "vec.h"

Vec2 combination_sum3(int k, int n) {
    Vec2 out = {0};
    for (int mask = 511; mask > 0; mask--) { /* the highest of the 9 bits stands for the digit 1 */
        Vec digits = {0};
        int sum = 0;
        for (int digit = 1; digit <= 9; digit++) {
            if ((mask >> (9 - digit) & 1) == 0) continue;
            vec_push(&digits, digit);
            sum += digit;
        }
        if (digits.len == k && sum == n) vec2_push(&out, digits);
        else vec_free(&digits);
    }
    return out;
}
