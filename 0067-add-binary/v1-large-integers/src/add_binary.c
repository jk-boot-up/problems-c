#include "add_binary.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

/* A large number: 32-bit words, the least significant one first; words beyond len are 0. */
typedef struct {
    uint32_t *words;
    int len;
} Big;

/* Reads a number in base 2; the words array has room for `room` words. */
static Big parse(const char *s, int room) {
    Big b = {xcalloc((size_t)room, sizeof(uint32_t)), 0};
    for (; *s; s++) { /* number = number * 2 + digit */
        uint32_t carry = (uint32_t)(*s - '0');
        for (int i = 0; i < b.len; i++) {
            uint32_t top = b.words[i] >> 31;
            b.words[i] = b.words[i] << 1 | carry;
            carry = top;
        }
        if (carry) b.words[b.len++] = carry;
    }
    return b;
}

char *add_binary(const char *a, const char *b) {
    int room = (int)(strlen(a) + strlen(b)) / 32 + 2;
    Big x = parse(a, room), y = parse(b, room);
    uint64_t carry = 0;
    for (int i = 0; i < room; i++) {
        carry += (uint64_t)x.words[i] + y.words[i];
        x.words[i] = (uint32_t)carry;
        carry >>= 32;
    }
    StrBuf out = {0};
    for (int bit = room * 32 - 1; bit >= 0; bit--) {
        int digit = x.words[bit / 32] >> (bit % 32) & 1;
        if (digit || out.len > 0 || bit == 0) sb_char(&out, (char)('0' + digit)); /* skip leading zeros */
    }
    free(x.words);
    free(y.words);
    return sb_take(&out);
}
