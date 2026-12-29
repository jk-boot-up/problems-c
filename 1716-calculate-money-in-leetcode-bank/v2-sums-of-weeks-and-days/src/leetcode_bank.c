#include "leetcode_bank.h"

int total_money(int n) {
    int w = n / 7, d = n % 7;
    return 28 * w + 7 * w * (w - 1) / 2 + d * (w + 1) + d * (d - 1) / 2;
}
