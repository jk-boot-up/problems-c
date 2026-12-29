#include "even_number_of_digits.h"

#include <stdio.h>

int find_numbers(const int *nums, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        char text[12];
        if (snprintf(text, sizeof text, "%d", nums[i]) % 2 == 0) count++; /* snprintf returns the length */
    }
    return count;
}
