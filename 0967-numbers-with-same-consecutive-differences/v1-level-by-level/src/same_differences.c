#include "same_differences.h"

#include "vec.h"

Vec nums_same_consec_diff(int n, int k) {
    Vec level = {0};
    for (int digit = 1; digit <= 9; digit++) vec_push(&level, digit);
    for (int length = 2; length <= n; length++) {
        Vec next = {0};
        for (int i = 0; i < level.len; i++) {
            int number = level.data[i], last = number % 10;
            if (last >= k) vec_push(&next, 10 * number + last - k);
            if (k > 0 && last + k <= 9) vec_push(&next, 10 * number + last + k);
        }
        vec_free(&level);
        level = next;
    }
    return level;
}
