#include "remove_digit.h"

#include <string.h>

#include "util.h"

char *remove_digit(const char *number, char digit) {
    int cut = 0;
    for (int i = 0; number[i]; i++) {
        if (number[i] != digit) continue;
        cut = i;
        if (number[i + 1] > digit) break;
    }
    char *result = copy_str(number);
    strcpy(result + cut, number + cut + 1);
    return result;
}
