#include "detect_capital.h"

#include <ctype.h>
#include <stdbool.h>

bool detect_capital_use(const char *word) {
    if (!word[1]) return true;
    bool upper = isupper((unsigned char)word[1]);
    if (upper && islower((unsigned char)word[0])) return false;
    for (const char *c = word + 2; *c; c++) {
        if ((isupper((unsigned char)*c) != 0) != upper) return false;
    }
    return true;
}
