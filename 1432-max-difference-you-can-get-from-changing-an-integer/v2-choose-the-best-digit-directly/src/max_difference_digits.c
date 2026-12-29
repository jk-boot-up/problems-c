#include "max_difference_digits.h"

#include <stdio.h>
#include <string.h>

/* Returns the number after replacing the digit from, which may also be '\0' for no change. */
static int replaced(const char *digits, char from, char to) {
    int value = 0;
    for (; *digits; digits++) value = 10 * value + (*digits == from ? to : *digits) - '0';
    return value;
}

int max_diff(int num) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", num);
    int high = replaced(digits, digits[strspn(digits, "9")], '9'); /* the first digit that is not 9 */
    if (digits[0] != '1') return high - replaced(digits, digits[0], '1');
    return high - replaced(digits, digits[strspn(digits, "01")], '0');
}
