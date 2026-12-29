#include "alternating_binary_string.h"

#include "util.h"

int min_operations(const char *s) {
    int wrong = 0, n = 0; /* wrong: differences to 0101... */
    for (; s[n]; n++) wrong += s[n] - '0' != n % 2;
    return imin(wrong, n - wrong);
}
