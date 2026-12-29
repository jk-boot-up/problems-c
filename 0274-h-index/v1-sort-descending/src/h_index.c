#include "h_index.h"

#include <stdlib.h>

#include "util.h"

int h_index(const int *citations, int n) {
    int *c = copy_ints(citations, n);
    sort_ints(c, n);
    int h = 0;
    while (h < n && c[n - 1 - h] > h) {
        h++;
    }
    free(c);
    return h;
}
