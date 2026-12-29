#include "to_hex.h"

#include "util.h"

char *to_hex(int num) {
    long long value = num < 0 ? num + (1LL << 32) : num;
    char digits[9] = "";
    int from = 8; /* the digits are written from the end */
    do {
        int digit = (int)(value % 16);
        digits[--from] = (char)(digit < 10 ? '0' + digit : 'a' + digit - 10);
        value /= 16;
    } while (value > 0);
    return copy_str(digits + from);
}
