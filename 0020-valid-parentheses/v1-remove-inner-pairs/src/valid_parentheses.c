#include "valid_parentheses.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

bool is_valid(const char *s) {
    char *left = copy_str(s);
    size_t before;
    do { /* one pass deletes the pairs that are next to each other */
        before = strlen(left);
        size_t k = 0;
        for (size_t i = 0; i < before; ) {
            char a = left[i], b = left[i + 1];
            if ((a == '(' && b == ')') || (a == '[' && b == ']') || (a == '{' && b == '}')) i += 2;
            else left[k++] = left[i++];
        }
        left[k] = '\0';
    } while (strlen(left) < before);
    bool empty = *left == '\0';
    free(left);
    return empty;
}
