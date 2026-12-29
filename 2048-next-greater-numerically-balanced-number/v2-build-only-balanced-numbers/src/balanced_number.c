#include "balanced_number.h"

/*
 * Returns the smallest balanced number above the limit that starts with the digits of number, which are counted in count,
 * and has left further digits; or 0.
 */
static int build(int number, int left, int limit, int count[10]) {
    int missing = 0;
    for (int d = 1; d < 10; d++) {
        if (count[d] > d) return 0;
        if (count[d] > 0) missing += d - count[d];
    }
    if (missing > left) return 0;
    if (left == 0) return number > limit ? number : 0;
    int found = 0;
    for (int d = 1; d < 10 && found == 0; d++) {
        count[d]++;
        found = build(10 * number + d, left - 1, limit, count);
        count[d]--;
    }
    return found;
}

int next_beautiful_number(int n) {
    int count[10] = {0}, length = 1, found;
    for (int rest = n; rest >= 10; rest /= 10) length++;
    while ((found = build(0, length, n, count)) == 0) length++;
    return found;
}
