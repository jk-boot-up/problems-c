#include "even_number_of_digits.h"

int find_numbers(const int *nums, int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        int digits = 0;
        for (int x = nums[i]; x > 0; x /= 10) digits++;
        if (digits % 2 == 0) count++;
    }
    return count;
}
