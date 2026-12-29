#include "reverse_string.h"

#include <stdlib.h>

#include "util.h"

void reverse_string(char *s, int n) {
    char *copy = copy_mem(s, n);
    for (int i = 0; i < n; i++) s[i] = copy[n - 1 - i];
    free(copy);
}
