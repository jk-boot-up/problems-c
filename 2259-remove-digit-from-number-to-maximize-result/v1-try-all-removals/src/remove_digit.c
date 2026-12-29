#include "remove_digit.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *remove_digit(const char *number, char digit) {
    char *best = copy_str("");
    for (int i = 0; number[i]; i++) {
        if (number[i] != digit) continue;
        char *candidate = copy_str(number);
        strcpy(candidate + i, number + i + 1);
        if (strcmp(candidate, best) > 0) {
            free(best);
            best = candidate;
        } else {
            free(candidate);
        }
    }
    return best;
}
