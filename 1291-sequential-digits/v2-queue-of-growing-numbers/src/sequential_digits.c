#include "sequential_digits.h"

#include "vec.h"

Vec sequential_digits(int low, int high) {
    Vec out = {0};
    int queue[45], head = 0, tail = 0; /* 9 + 8 + ... + 1 numbers in all */
    for (int digit = 1; digit <= 9; digit++) queue[tail++] = digit;
    while (head < tail) {
        int x = queue[head++], last = x % 10;
        if (x >= low && x <= high) vec_push(&out, x);
        if (last < 9) queue[tail++] = 10 * x + last + 1;
    }
    return out;
}
