#include "deci_binary_partition.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

int min_partitions(const char *n) {
    char *digits = copy_str(n);
    int count = -1;
    for (bool changed = true; changed; count++) {
        changed = false;
        for (char *d = digits; *d; d++) {
            if (*d == '0') continue;
            --*d;
            changed = true;
        }
    }
    free(digits);
    return count;
}
