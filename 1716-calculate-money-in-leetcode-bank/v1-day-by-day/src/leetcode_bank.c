#include "leetcode_bank.h"

int total_money(int n) {
    int total = 0;
    for (int day = 0; day < n; day++) total += day / 7 + day % 7 + 1;
    return total;
}
