#ifndef VALID_NUMBER_H
#define VALID_NUMBER_H

#include <stdbool.h>

/* Returns whether s is a number: an optional sign, digits with an optional point, and an optional exponent such as e-7. */
bool is_number(const char *s);

#endif
