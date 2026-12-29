#include "three_digit_even.h"

int total_numbers(const int *digits, int n) {
    int stock[10] = {0}, count = 0;
    for (int i = 0; i < n; i++) stock[digits[i]]++;
    for (int x = 100; x < 1000; x += 2) {
        int a = x / 100, b = x / 10 % 10, c = x % 10;
        stock[a]--;
        stock[b]--;
        stock[c]--;
        count += stock[a] >= 0 && stock[b] >= 0 && stock[c] >= 0;
        stock[a]++;
        stock[b]++;
        stock[c]++;
    }
    return count;
}
