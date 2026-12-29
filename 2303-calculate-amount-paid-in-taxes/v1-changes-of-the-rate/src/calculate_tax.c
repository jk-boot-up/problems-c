#include "calculate_tax.h"

#include "util.h"

double calculate_tax(int (*brackets)[2], int n, int income) {
    int tax = 0, limit = 0, rate = 0;
    for (int i = 0; i < n; i++) {
        tax += imax(0, income - limit) * (brackets[i][1] - rate);
        limit = brackets[i][0];
        rate = brackets[i][1];
    }
    return tax / 100.0;
}
