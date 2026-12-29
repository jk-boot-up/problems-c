#include "add_to_array_form.h"

#include <stdio.h>

#include "util.h"
#include "vec.h"

enum { BASE = 1000000000 };

Vec add_to_array_form(const int *num, int n, int k) {
    Vec blocks = {0}; /* the number in base 10^9, lowest block first */
    for (int end = n; end > 0; end -= 9) {
        int block = 0;
        for (int i = imax(0, end - 9); i < end; i++) block = 10 * block + num[i];
        vec_push(&blocks, block);
    }
    long long carry = k;
    for (int i = 0; carry > 0; i++) {
        if (i == blocks.len) vec_push(&blocks, 0);
        carry += blocks.data[i];
        blocks.data[i] = (int)(carry % BASE);
        carry /= BASE;
    }
    Vec out = {0};
    for (int i = blocks.len - 1; i >= 0; i--) {
        char digits[12];
        snprintf(digits, sizeof digits, i == blocks.len - 1 ? "%d" : "%09d", blocks.data[i]);
        for (const char *d = digits; *d; d++) vec_push(&out, *d - '0');
    }
    vec_free(&blocks);
    return out;
}
