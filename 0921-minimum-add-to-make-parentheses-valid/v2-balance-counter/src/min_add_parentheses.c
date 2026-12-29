#include "min_add_parentheses.h"

int min_add_to_make_valid(const char *s) {
    int open = 0, added = 0;
    for (; *s; s++) {
        if (*s == '(') open++;
        else if (open > 0) open--;
        else added++;
    }
    return added + open;
}
