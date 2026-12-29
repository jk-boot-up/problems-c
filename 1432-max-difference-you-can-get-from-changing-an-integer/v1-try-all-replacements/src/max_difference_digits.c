#include "max_difference_digits.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

int max_diff(int num) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", num);
    int high = num, low = num;
    for (char x = '0'; x <= '9'; x++) {
        for (char y = '0'; y <= '9'; y++) {
            char changed[12];
            strcpy(changed, digits);
            for (char *c = changed; *c; c++) {
                if (*c == x) *c = y;
            }
            if (changed[0] == '0') continue;
            high = imax(high, atoi(changed));
            low = imin(low, atoi(changed));
        }
    }
    return high - low;
}
