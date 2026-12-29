#include "three_digit_even.h"

#include <stdbool.h>

#include "vec.h"

Vec find_even_numbers(const int *digits, int n) {
    bool found[1000] = {false};
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            for (int c = 0; c < n; c++) {
                if (a == b || b == c || a == c || digits[a] == 0 || digits[c] % 2 == 1) continue;
                found[100 * digits[a] + 10 * digits[b] + digits[c]] = true;
            }
        }
    }
    Vec out = {0};
    for (int x = 100; x < 1000; x += 2) {
        if (found[x]) vec_push(&out, x);
    }
    return out;
}
