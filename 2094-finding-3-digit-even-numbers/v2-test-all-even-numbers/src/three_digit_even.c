#include "three_digit_even.h"

#include "vec.h"

Vec find_even_numbers(const int *digits, int n) {
    int count[10] = {0};
    for (int i = 0; i < n; i++) count[digits[i]]++;
    Vec out = {0};
    for (int x = 100; x < 1000; x += 2) {
        int a = x / 100, b = x / 10 % 10, c = x % 10;
        count[a]--;
        count[b]--;
        count[c]--;
        if (count[a] >= 0 && count[b] >= 0 && count[c] >= 0) vec_push(&out, x);
        count[a]++;
        count[b]++;
        count[c]++;
    }
    return out;
}
