#include "three_digit_even.h"

#include "hash_map.h"

int total_numbers(const int *digits, int n) {
    HashMap found = {0};
    for (int a = 0; a < n; a++) {
        for (int b = 0; b < n; b++) {
            for (int c = 0; c < n; c++) {
                if (a == b || b == c || a == c || digits[a] == 0 || digits[c] % 2 == 1) continue;
                map_add(&found, 100 * digits[a] + 10 * digits[b] + digits[c]);
            }
        }
    }
    int count = found.size;
    map_free(&found);
    return count;
}
