#include "calculate_tax.h"

#include "util.h"

double calculate_tax(int (*brackets)[2], int n, int income) {
    int tax = 0, lower = 0;
    for (int i = 0; i < n && income > lower; i++) {
        tax += (imin(brackets[i][0], income) - lower) * brackets[i][1];
        lower = brackets[i][0];
    }
    return tax / 100.0;
}
