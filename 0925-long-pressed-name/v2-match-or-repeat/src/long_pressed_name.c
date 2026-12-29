#include "long_pressed_name.h"

#include <stdbool.h>

bool is_long_pressed_name(const char *name, const char *typed) {
    for (int j = 0; typed[j]; j++) {
        if (*name == typed[j]) name++;
        else if (j == 0 || typed[j] != typed[j - 1]) return false;
    }
    return !*name;
}
