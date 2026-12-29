#include "perfect_number.h"

#include <stdbool.h>

bool check_perfect_number(int num) {
    static const int EXPONENTS[] = {2, 3, 5, 7, 13};
    for (int i = 0; i < 5; i++) {
        int p = EXPONENTS[i];
        if ((1 << (p - 1)) * ((1 << p) - 1) == num) return true;
    }
    return false;
}
