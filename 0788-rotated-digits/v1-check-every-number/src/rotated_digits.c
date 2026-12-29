#include "rotated_digits.h"

#include <stdbool.h>

int rotated_digits(int n) {
    int good = 0;
    for (int i = 1; i <= n; i++) {
        bool valid = true, changed = false;
        for (int x = i; x > 0; x /= 10) {
            int d = x % 10;
            if (d == 3 || d == 4 || d == 7) valid = false;
            if (d == 2 || d == 5 || d == 6 || d == 9) changed = true;
        }
        good += valid && changed;
    }
    return good;
}
