#include "detect_capital.h"

#include <ctype.h>
#include <stdbool.h>

bool detect_capital_use(const char *word) {
    int capitals = 0, n = 0;
    for (; word[n]; n++) capitals += isupper((unsigned char)word[n]) != 0;
    return capitals == 0 || capitals == n || (capitals == 1 && isupper((unsigned char)word[0]));
}
