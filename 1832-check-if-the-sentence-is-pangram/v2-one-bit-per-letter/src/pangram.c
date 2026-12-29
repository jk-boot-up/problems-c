#include "pangram.h"

#include <stdbool.h>

bool check_if_pangram(const char *sentence) {
    int seen = 0;
    for (; *sentence; sentence++) seen |= 1 << (*sentence - 'a');
    return seen == (1 << 26) - 1;
}
