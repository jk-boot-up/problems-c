#ifndef LONG_PRESSED_NAME_H
#define LONG_PRESSED_NAME_H

#include <stdbool.h>

/* Returns whether typed can come from typing the name if some keys were pressed too long and repeated their character. */
bool is_long_pressed_name(const char *name, const char *typed);

#endif
