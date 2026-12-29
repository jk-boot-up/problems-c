#include "maximum69_number.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int maximum69_number(int num) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", num);
    char *six = strchr(digits, '6');
    if (six) *six = '9';
    return atoi(digits);
}
