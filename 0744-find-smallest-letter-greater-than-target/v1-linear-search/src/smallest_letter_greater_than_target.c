#include "smallest_letter_greater_than_target.h"

char next_greatest_letter(const char *letters, char target) {
    for (const char *c = letters; *c; c++) {
        if (*c > target) return *c;
    }
    return letters[0];
}
