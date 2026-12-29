#include "clear_digits.h"

#include <string.h>

#include "util.h"

char *clear_digits(const char *s) {
    char *text = copy_str(s), *digit;
    while (*(digit = text + strcspn(text, "0123456789"))) memmove(digit - 1, digit + 1, strlen(digit));
    return text;
}
