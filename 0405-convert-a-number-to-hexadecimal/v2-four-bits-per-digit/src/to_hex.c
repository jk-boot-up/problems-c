#include "to_hex.h"

#include "util.h"

char *to_hex(int num) {
    char digits[9] = "";
    int from = 8; /* the digits are written from the end */
    unsigned bits = (unsigned)num;
    do digits[--from] = "0123456789abcdef"[bits & 15]; while ((bits >>= 4) != 0);
    return copy_str(digits + from);
}
