#include "divisible_digit_product.h"

int smallest_number(int n, int t) {
    int front = 1, tens = n - n % 10; /* front: product of all digits but the last one */
    for (int rest = n / 10; rest > 0; rest /= 10) front *= rest % 10;
    for (int last = n % 10; last < 10; last++) {
        if (front * last % t == 0) return tens + last;
    }
    return tens + 10;
}
