#include "lemonade_change.h"

#include <stdbool.h>

static bool serve(const int *bills, int n, int fives, int tens) {
    if (fives < 0 || tens < 0) return false;
    if (n == 0) return true;
    if (*bills == 5) return serve(bills + 1, n - 1, fives + 1, tens);
    if (*bills == 10) return serve(bills + 1, n - 1, fives - 1, tens + 1);
    return serve(bills + 1, n - 1, fives - 1, tens - 1) || serve(bills + 1, n - 1, fives - 3, tens);
}

bool lemonade_change(const int *bills, int n) {
    return serve(bills, n, 0, 0);
}
