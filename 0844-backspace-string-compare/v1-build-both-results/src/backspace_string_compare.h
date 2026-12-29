#ifndef BACKSPACE_STRING_COMPARE_H
#define BACKSPACE_STRING_COMPARE_H

#include <stdbool.h>

/* Each '#' is a press of the backspace key. Returns whether typing both texts gives the same result. */
bool backspace_compare(const char *s, const char *t);

#endif
