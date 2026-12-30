#include "smallest_repunit.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int smallest_repunit_div_by_k(int k) {
    bool *seen = xcalloc((size_t)k, sizeof *seen);
    int remainder = 1 % k, length = 1;
    while (remainder != 0 && !seen[remainder]) {
        seen[remainder] = true;
        remainder = (10 * remainder + 1) % k;
        length++;
    }
    free(seen);
    return remainder == 0 ? length : -1;
}
