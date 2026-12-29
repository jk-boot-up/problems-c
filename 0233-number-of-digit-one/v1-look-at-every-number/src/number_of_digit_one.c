#include "number_of_digit_one.h"

int count_digit_one(int n) {
    int count = 0;
    for (int i = 1; i <= n; i++) {
        for (int x = i; x > 0; x /= 10) count += x % 10 == 1;
    }
    return count;
}
