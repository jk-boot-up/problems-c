#include "plus_one.h"

#include <stdint.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* A large number: 32-bit words, the least significant one first. */
typedef struct {
    uint32_t *words;
    int len;
} Big;

/* number = number * factor + add; there must be room for one more word. */
static void multiply_add(Big *b, uint32_t factor, uint32_t add) {
    uint64_t carry = add;
    for (int i = 0; i < b->len; i++) {
        carry += (uint64_t)b->words[i] * factor;
        b->words[i] = (uint32_t)carry;
        carry >>= 32;
    }
    if (carry) b->words[b->len++] = (uint32_t)carry;
}

/* number = number / divisor; returns the remainder. */
static uint32_t divide(Big *b, uint32_t divisor) {
    uint64_t rest = 0;
    for (int i = b->len - 1; i >= 0; i--) {
        rest = rest << 32 | b->words[i];
        b->words[i] = (uint32_t)(rest / divisor);
        rest %= divisor;
    }
    while (b->len > 0 && b->words[b->len - 1] == 0) b->len--;
    return (uint32_t)rest;
}

Vec plus_one(const int *digits, int n) {
    Big number = {xmalloc((size_t)(n / 8 + 2) * sizeof(uint32_t)), 0}; /* a word holds more than 8 digits */
    for (int i = 0; i < n; i++) multiply_add(&number, 10, (uint32_t)digits[i]);
    multiply_add(&number, 1, 1);
    Vec out = {0};
    while (number.len > 0) vec_push(&out, (int)divide(&number, 10)); /* last digit first */
    for (int l = 0, r = out.len - 1; l < r; l++, r--) swap_int(&out.data[l], &out.data[r]);
    free(number.words);
    return out;
}
