#include "sequential_digits.h"

#include "vec.h"

Vec sequential_digits(int low, int high) {
    Vec out = {0};
    for (int length = 2; length <= 9; length++) {
        for (int start = 1; start + length <= 10; start++) {
            int value = 0;
            for (int digit = start; digit < start + length; digit++) value = 10 * value + digit;
            if (value >= low && value <= high) vec_push(&out, value);
        }
    }
    return out;
}
