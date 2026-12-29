#include "happy_prefix.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *longest_prefix(const char *s) {
    size_t n = strlen(s), length = n - 1;
    while (length > 0 && memcmp(s, s + n - length, length) != 0) length--;
    return copy_mem(s, (int)length);
}
