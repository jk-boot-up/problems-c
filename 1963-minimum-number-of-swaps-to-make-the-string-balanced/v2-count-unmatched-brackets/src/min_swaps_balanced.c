#include "min_swaps_balanced.h"

int min_swaps(const char *s) {
    int open = 0, unmatched = 0;
    for (; *s; s++) {
        if (*s == '[') open++;
        else if (open > 0) open--;
        else unmatched++;
    }
    return (unmatched + 1) / 2;
}
