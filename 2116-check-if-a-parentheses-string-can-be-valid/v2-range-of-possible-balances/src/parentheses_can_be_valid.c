#include "parentheses_can_be_valid.h"

#include <stdbool.h>
#include <string.h>

bool can_be_valid(const char *s, const char *locked) {
    if (strlen(s) % 2 == 1) return false;
    int low = 0, high = 0;
    for (int i = 0; s[i]; i++) {
        bool loose = locked[i] == '0', open = s[i] == '(';
        low += open && !loose ? 1 : -1;
        high += open || loose ? 1 : -1;
        if (high < 0) return false;
        if (low < 0) low += 2;
    }
    return low == 0;
}
